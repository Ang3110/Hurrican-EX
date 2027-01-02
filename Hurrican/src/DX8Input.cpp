// File : DX8Input.cpp

// --------------------------------------------------------------------------------------
//
// Handle keyboard, mouse and controller input
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "DX8Input.hpp"
#include <algorithm>
#include <vector>
#include "Gameplay.hpp"
#include "Globals.hpp"
#include "Logdatei.hpp"
#include "Main.hpp"

// --------------------------------------------------------------------------------------
// Variables
// --------------------------------------------------------------------------------------

const bool *TastaturPuffer;

#if 0
// --------------------------------------------------------------------------------------
// Joystick with ForceFeedback Enumeration Callback function
// --------------------------------------------------------------------------------------

bool EnumForceFeedbackDevices(int lpddi, void *pv) {
    return true;
}
// --------------------------------------------------------------------------------------
// Joystick enumeration callback function
// --------------------------------------------------------------------------------------

bool EnumJoystickDevices(int lpddi, void *pv) {
    return true;
}
#endif


// --------------------------------------------------------------------------------------
// Class functions
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// DirectInput Class
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

DirectInputClass::DirectInputClass() {
#if 0
    // Reset all input devices at start
    MausX = 0;
    MausY = 0;
    MausButtons.reset();
#endif

    JoysticksFound = 0;
#if defined(GCW)
    InternalJoystickIndex = 0;  // DKS: Set to the device's internal joystick controls, default is 0.
#endif                          // GCW
}

// --------------------------------------------------------------------------------------
// Destructor
// --------------------------------------------------------------------------------------

DirectInputClass::~DirectInputClass() = default;

// --------------------------------------------------------------------------------------
// Initialize DirectInput
// initialize keyboard and mouse, and joystick if present
// --------------------------------------------------------------------------------------
bool DirectInputClass::Init() {
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD))
        Protokoll << "SDL game controller initialization: " << SDL_GetError() << std::endl;

    // Poll input state while keeping the device-change events enabled.
    SDL_SetEventEnabled(SDL_EVENT_JOYSTICK_AXIS_MOTION, false);
    SDL_SetEventEnabled(SDL_EVENT_JOYSTICK_BALL_MOTION, false);
    SDL_SetEventEnabled(SDL_EVENT_JOYSTICK_HAT_MOTION, false);
    SDL_SetEventEnabled(SDL_EVENT_JOYSTICK_BUTTON_DOWN, false);
    SDL_SetEventEnabled(SDL_EVENT_JOYSTICK_BUTTON_UP, false);
    SDL_SetEventEnabled(SDL_EVENT_GAMEPAD_AXIS_MOTION, false);
    SDL_SetEventEnabled(SDL_EVENT_GAMEPAD_BUTTON_DOWN, false);
    SDL_SetEventEnabled(SDL_EVENT_GAMEPAD_BUTTON_UP, false);

    TastaturPuffer = SDL_GetKeyboardState(&NumberOfKeys);
    Protokoll << "SDL3 polling for " << NumberOfKeys << " keys!" << std::endl;

    std::string gcdb(g_storage_ext);
    gcdb.append("/data/gamecontrollerdb.txt");
    int res = SDL_AddGamepadMappingsFromFile(gcdb.c_str());
    if (res > 0) {
        Protokoll << "Loaded " << res << " mappings from game controller db" << std::endl;
    }
    RefreshJoysticks();
    return true;
}

void DirectInputClass::RefreshJoysticks() {
    for (int slot = 0; slot < MAX_JOYSTICKS; ++slot)
        if (Joysticks[slot].Active && !Joysticks[slot].IsAttached())
            Joysticks[slot].Exit(slot);

    // Retain assigned slots when a gamepad is disconnected or a new pad appears.
    int count = 0;
    SDL_JoystickID *devices = SDL_GetJoysticks(&count);
    for (int device = 0; devices && device < count; ++device) {
        const SDL_JoystickID id = devices[device];
        auto existing = std::find_if(std::begin(Joysticks), std::end(Joysticks), [id](const auto &joystick) {
            return joystick.Instance() == id;
        });
        if (existing != std::end(Joysticks)) {
            // A mapping may be installed after the raw joystick was opened.
            if (existing->HasControllerMapping() != SDL_IsGamepad(id)) {
                const int slot = static_cast<int>(existing - std::begin(Joysticks));
                existing->Exit(slot);
                existing->Init(id);
            } else {
                existing->RefreshBindings();
            }
            continue;
        }
        auto slot = std::find_if(std::begin(Joysticks), std::end(Joysticks), [](const auto &joystick) {
            return !joystick.Active;
        });
        if (slot == std::end(Joysticks))
            break;
        if (!slot->Init(id))
            continue;
#if defined(GCW)
        if (slot->JoystickName == "linkdev device (Analog 2-axis 8-button 2-hat)") {
            slot->JoystickName = "GCW Zero";
            InternalJoystickIndex = static_cast<int>(slot - std::begin(Joysticks));
        }
#endif
    }

    SDL_free(devices);
    JoysticksFound = MAX_JOYSTICKS;
    while (JoysticksFound > 0 && !Joysticks[JoysticksFound - 1].Active)
        --JoysticksFound;
    JoystickFound = JoysticksFound > 0;
    AssignPlayerJoysticks();
    UpdateJoysticks();
}

void DirectInputClass::AssignPlayerJoysticks() {
    std::bitset<MAX_JOYSTICKS> claimed;

    // An explicit choice owns its slot even while the controller is unplugged.
    for (auto &player : Player) {
        if (player.ControlType != CONTROLTYPE_JOY)
            continue;
        const int slot = player.JoystickIndex;
        if (slot >= 0 && slot < MAX_JOYSTICKS && !claimed[slot])
            claimed.set(slot);
        else
            player.ControlType = CONTROLTYPE_AUTO;  // Repair old duplicate assignments.
    }

    // Keep each automatic assignment that still has its controller.
    for (auto &player : Player) {
        if (player.ControlType != CONTROLTYPE_AUTO)
            continue;
        const int slot = player.JoystickIndex;
        if (GetJoystick(slot) && !claimed[slot])
            claimed.set(slot);
        else
            player.JoystickIndex = -1;
    }

    for (auto &player : Player) {
        if (player.ControlType != CONTROLTYPE_AUTO || player.JoystickIndex >= 0)
            continue;
        for (int slot = NextJoystick(-1); slot >= 0; slot = NextJoystick(slot)) {
            if (!claimed[slot]) {
                player.JoystickIndex = slot;
                claimed.set(slot);
                break;
            }
        }
    }
}

void DirectInputClass::CyclePlayerJoystick(int player, int steps) {
    auto &current = Player[player];
    const auto &other = Player[1 - player];
    if (steps == 0) return;
    constexpr int automatic = -2, keyboard = -1;
    std::vector<int> choices{automatic, keyboard};
    for (int slot = NextJoystick(-1); slot >= 0; slot = NextJoystick(slot))
        if (other.ControlType != CONTROLTYPE_JOY || slot != other.JoystickIndex)
            choices.push_back(slot);
    const int slot = current.ControlType == CONTROLTYPE_AUTO ? automatic :
                     current.ControlType == CONTROLTYPE_KEYBOARD ? keyboard : current.JoystickIndex;
    const auto it = std::lower_bound(choices.begin(), choices.end(), slot);
    int index = static_cast<int>(it - choices.begin());
    // Continue from the disconnected controller's position in the device list.
    if (steps > 0 && (it == choices.end() || *it != slot)) --index;
    const int count = static_cast<int>(choices.size());
    const int next = choices[(index + steps % count + count) % count];
    current.ControlType = next == automatic ? CONTROLTYPE_AUTO : next == keyboard ? CONTROLTYPE_KEYBOARD : CONTROLTYPE_JOY;
    if (next != keyboard) current.JoystickIndex = next == automatic ? player : next;
    AssignPlayerJoysticks();
}

const DirectJoystickClass *DirectInputClass::GetJoystick(int slot) const {
    return slot >= 0 && slot < JoysticksFound && Joysticks[slot].Active ? &Joysticks[slot] : nullptr;
}

bool DirectInputClass::AnyPauseButtonDown() const {
    for (int slot = NextJoystick(-1); slot >= 0; slot = NextJoystick(slot))
        if (Joysticks[slot].ButtonStartPressed())
            return true;
    return false;
}

int DirectInputClass::NextJoystick(int after) const {
    for (int slot = after + 1; slot < JoysticksFound; ++slot)
        if (Joysticks[slot].Active)
            return slot;
    return -1;
}

const DirectJoystickClass &DirectInputClass::MenuJoystick() const {
    if (const auto *assigned = Player[0].GetJoystick())
        return *assigned;
    const int first = NextJoystick(-1);
    return Joysticks[first >= 0 ? first : 0];
}

// --------------------------------------------------------------------------------------
// Ending DirectInput
// --------------------------------------------------------------------------------------

void DirectInputClass::Exit() {
    for (int i = 0; i < JoysticksFound; i++) {
        Joysticks[i].Exit(i);
    }

    JoystickFound = false;
    JoysticksFound = 0;

    Protokoll << "-> SDL/OpenGL input shutdown successfully completed !" << std::endl;
}

// --------------------------------------------------------------------------------------
// Retrieve keys and store them in the buffer
// --------------------------------------------------------------------------------------

bool DirectInputClass::UpdateTastatur() {
    SDL_PumpEvents();
    return true;
}

#if 0
// --------------------------------------------------------------------------------------
// Mouse query true = buffered false = unbuffered
// --------------------------------------------------------------------------------------

bool DirectInputClass::UpdateMaus(bool gepuffert) {
    // Position
    float x, y;
    const SDL_MouseButtonFlags buttons = SDL_GetMouseState(&x, &y);
    MausX = static_cast<int>(x);
    MausY = static_cast<int>(y);

    // Buttons
    MausButtons[0] = ((buttons & SDL_BUTTON_MASK(1)) == SDL_BUTTON_MASK(1));
    MausButtons[1] = ((buttons & SDL_BUTTON_MASK(2)) == SDL_BUTTON_MASK(2));
    MausButtons[2] = ((buttons & SDL_BUTTON_MASK(3)) == SDL_BUTTON_MASK(3));

    MausX = std::clamp(MausX, 0, RENDERWIDTH);
    MausY = std::clamp(MausY, 0, RENDERHEIGHT);

    return true;
}

// --------------------------------------------------------------------------------------
// Reacquire Keyboard (if window changed eg)
// --------------------------------------------------------------------------------------

void DirectInputClass::AcquireKeyboard() {}
#endif

// --------------------------------------------------------------------------------------
// Update all joysticks
// --------------------------------------------------------------------------------------

void DirectInputClass::UpdateJoysticks() {
    SDL_PumpEvents();
    SDL_UpdateJoysticks();
    for (int i = 0; i < JoysticksFound; ++i) {
        auto &pad = Joysticks[i];
        if (!pad.Active)
            continue;
        float deadzone = DefaultStickDeadzone;
        for (const auto &player : Player) {
            if (player.GetJoystick() == &pad) {
                deadzone = player.stickDeadzone;
                break;
            }
        }
        pad.Update(deadzone);
    }
}

// --------------------------------------------------------------------------------------
// Check if no button is pressed anymore
// --------------------------------------------------------------------------------------

bool DirectInputClass::AreAllKeysReleased() const {
    for (int i = 0; i < NumberOfKeys; i++)
        if (TastaturPuffer[i] != 0)
            return false;

    return true;
}

// --------------------------------------------------------------------------------------
// Check if any button is pressed
// --------------------------------------------------------------------------------------

bool DirectInputClass::AnyKeyDown() const {
    return !AreAllKeysReleased();
}

// --------------------------------------------------------------------------------------
// Check if any button is pressed
// --------------------------------------------------------------------------------------

bool DirectInputClass::AnyButtonDown() const {
    if (!JoystickFound)
        return false;

    for (int i = 0; i < JoysticksFound; i++)
        if (Joysticks[i].AnyButtonDown())
            return true;

    return false;
}

// DKS - GCW Zero handheld-specific button strings
#if defined(GCW)
#define GCW_MAX_BUTTONS 8
static char InternalButtonNumToStringMap[8][10] = {
    "B",  // Button 0
    "A", "Y", "X", "Select", "Start", "L",
    "R"  // Button 7
};
#endif  // GCW

// DKS - Added helper function to facilitate customized naming of joystick buttons and
//      when not customized, to report joy buttons as ranging 1..99 instead of 0..98
const char *DirectInputClass::MapButtonToString(int joy_idx, int button) {
    static char buf[60];

    if (button < 0) {
        return TextArray[TEXT::NICHT_DEFINIERT];
    } else {
        if (const auto *joystick = GetJoystick(joy_idx))
            if (const char *name = joystick->BindingName(button))
                return name;
#ifdef GCW
        // Special case for GCW Zero's internal controls:
        if (joy_idx == GetInternalJoystickIndex() && button < GCW_MAX_BUTTONS) {
            return InternalButtonNumToStringMap[button];
        } else
#endif  // GCW
        // Non-platform-specific generic code for all joysticks:
        {
            // Report button numbers as ranging from 1..99 instead of 0..98
            snprintf(buf, 20, "%d", button + 1);
            return buf;
        }
    }
}

// DKS - Convenience function for when in the actual game
#if defined(GCW)
bool DirectInputClass::InternalJoystickMainMenuButtonDown() {
    int joy_idx = GetInternalJoystickIndex();
    int button_idx = GetInternalJoystickMainMenuButton();
    return joy_idx >= 0 && joy_idx < JoysticksFound && Joysticks[joy_idx].ButtonPressed(button_idx);
}
#endif  // GCW
