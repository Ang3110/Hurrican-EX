// Joystick input (original class by Jörg M. Winterstein).

#include "DX8Joystick.hpp"
#include "Gameplay.hpp"
#include "Logdatei.hpp"

#include <algorithm>
#include <utility>

namespace {
constexpr Uint16 rumble[] = {20000, 40000, 60000, 30000};
constexpr int RAW_ENTER = 0;
constexpr int RAW_BACK = 1;
constexpr int RAW_DELETE = 4;

int HatAngle(Uint8 directions) {
    switch (directions) {
        case SDL_HAT_UP:        return 0;
        case SDL_HAT_RIGHTUP:   return 4500;
        case SDL_HAT_RIGHT:     return 9000;
        case SDL_HAT_RIGHTDOWN: return 13500;
        case SDL_HAT_DOWN:      return 18000;
        case SDL_HAT_LEFTDOWN:  return 22500;
        case SDL_HAT_LEFT:      return 27000;
        case SDL_HAT_LEFTUP:    return 31500;
        default:                return -1;
    }
}

constexpr float STICK_SCALE = 1000.0f / 32768.0f;
constexpr Uint8 directionBits[] = {SDL_HAT_LEFT, SDL_HAT_RIGHT, SDL_HAT_DOWN, SDL_HAT_UP};

int StickAxis(Sint16 raw, float deadzone) {
    const int axis = static_cast<int>(raw * STICK_SCALE);
    return std::abs(axis) > deadzone ? axis : 0;
}

Uint8 StickDirections(int x, int y) {
    return (x < 0 ? SDL_HAT_LEFT : 0) | (x > 0 ? SDL_HAT_RIGHT : 0) |
           (y < 0 ? SDL_HAT_UP : 0) | (y > 0 ? SDL_HAT_DOWN : 0);
}

bool TriggerPressed(Sint16 position, bool wasPressed) {
    // Hysteresis keeps the digital action steady near the actuation point.
    return position >= (wasPressed ? 5000 : 8000);
}
}

DirectJoystickClass::DirectJoystickClass()
    : lpDIJoystick(nullptr), NumButtons(0), NumAxis(0), NumHats(0),
      CanForceFeedback(false), Active(false), JoystickX(0), JoystickY(0), JoystickPOV(-1) {}

DirectJoystickClass::~DirectJoystickClass() = default;

void DirectJoystickClass::ForceFeedbackEffect(int nr, RumbleStrength strength, float intensity) const {
    const int level = static_cast<int>(strength);
    if (IsAttached() && CanForceFeedback && level > 0 && level < static_cast<int>(RumbleStrength::Count) &&
        nr >= 0 && nr < static_cast<int>(std::size(rumble))) {
        const auto amplitude = static_cast<Uint16>(rumble[nr] * std::clamp(intensity, 0.0f, 1.0f) * level / static_cast<int>(RumbleStrength::High));
        SDL_RumbleJoystick(lpDIJoystick, amplitude, amplitude, 100 * (nr + 1));
    }
}

void DirectJoystickClass::StopForceFeedbackEffect(int) const {
    if (IsAttached() && CanForceFeedback)
        SDL_RumbleJoystick(lpDIJoystick, 0, 0, 0);
}

bool DirectJoystickClass::Init(SDL_JoystickID joy) {
    if (SDL_IsGamepad(joy))
        controller = SDL_OpenGamepad(joy);
    lpDIJoystick = controller ? SDL_GetGamepadJoystick(controller) : SDL_OpenJoystick(joy);

    if (!lpDIJoystick) {
        Protokoll << "Cannot open joystick " << joy << ": " << SDL_GetError() << std::endl;
        return false;
    }

    Active = true;
    NumButtons = std::clamp(SDL_GetNumJoystickButtons(lpDIJoystick), 0, MAX_RAW_JOYSTICKBUTTONS);
    NumAxis = SDL_GetNumJoystickAxes(lpDIJoystick);
    NumHats = SDL_GetNumJoystickHats(lpDIJoystick);
    instance = SDL_GetJoystickID(lpDIJoystick);
    const char *name = controller ? SDL_GetGamepadName(controller) : SDL_GetJoystickName(lpDIJoystick);
    JoystickName = name ? name : "Joystick";

    CanForceFeedback = SDL_GetBooleanProperty(SDL_GetJoystickProperties(lpDIJoystick),
                                              SDL_PROP_JOYSTICK_CAP_RUMBLE_BOOLEAN, false);
    RefreshBindings();
    Protokoll << "Joystick " << joy << ": " << JoystickName
              << (HasControllerMapping() ? " (SDL game controller)" : " (raw joystick)") << std::endl;
    return true;
}

// Older profiles store raw button numbers. Cache the mapping on open/remap
// so polling and rendering controller prompts never allocate per frame.
void DirectJoystickClass::RefreshBindings() {
    rawButtons.fill(-1);
    rawAxes.reset();
    pauseButton = -1;
    pausePair = {-1, -1};
    pairReady = pairHeld = false;
    if (!controller) {
#if defined(GCW)
        if (JoystickName == "GCW Zero") {
            pauseButton = 5;
            return;
        }
#endif
        // Raw button 8 is a trigger on some Linux pads. Keep it bindable.
        if (NumButtons >= 6) pausePair = {4, 5};
        else if (NumButtons >= 2) pausePair = {0, 1};
        return;
    }

    if (SDL_GamepadHasButton(controller, SDL_GAMEPAD_BUTTON_START)) {
        pauseButton = ControllerButton(SDL_GAMEPAD_BUTTON_START);
    } else if (SDL_GamepadHasButton(controller, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) &&
               SDL_GamepadHasButton(controller, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) {
        pausePair = {ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER),
                     ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)};
    } else if (SDL_GamepadHasButton(controller, SDL_GAMEPAD_BUTTON_SOUTH) &&
               SDL_GamepadHasButton(controller, SDL_GAMEPAD_BUTTON_EAST)) {
        pausePair = {ControllerButton(SDL_GAMEPAD_BUTTON_SOUTH), ControllerButton(SDL_GAMEPAD_BUTTON_EAST)};
    } else if (NumButtons >= 2) {
        pausePair = {0, 1};
    }

    int count = 0;
    auto **bindings = SDL_GetGamepadBindings(controller, &count);
    for (int i = 0; bindings && i < count; ++i) {
        const auto &entry = *bindings[i];
        if (entry.input_type == SDL_GAMEPAD_BINDTYPE_BUTTON && entry.output_type == SDL_GAMEPAD_BINDTYPE_BUTTON)
            rawButtons[entry.output.button] = entry.input.button;
        if (entry.input_type == SDL_GAMEPAD_BINDTYPE_AXIS && entry.output_type == SDL_GAMEPAD_BINDTYPE_AXIS)
            rawAxes.set(entry.output.axis.axis);
    }
    SDL_free(bindings);
}

void DirectJoystickClass::Exit(int) {
    if (controller) {
        SDL_CloseGamepad(controller);
        controller = nullptr;
    } else if (lpDIJoystick) {
        SDL_CloseJoystick(lpDIJoystick);
    }
    instance = 0;
    pauseButton = -1;
    pausePair = {-1, -1};
    pairHeld = pairReady = false;
    lpDIJoystick = nullptr;
    Active = false;
    CanForceFeedback = false;
    NumButtons = 0;
    NumAxis = 0;
    NumHats = 0;
    JoystickName.clear();
    JoystickX = JoystickY = 0;
    JoystickPOV = -1;
    buttons.reset();
    directions.fill(SDL_HAT_CENTERED);
}

bool DirectJoystickClass::HasControllerMapping() const {
    return controller != nullptr;
}

bool DirectJoystickClass::IsAttached() const {
    return Active && SDL_JoystickConnected(lpDIJoystick);
}

bool DirectJoystickClass::Update(float deadzone) {
    const bool wasLT = buttons[CONTROLLER_LT];
    const bool wasRT = buttons[CONTROLLER_RT];
    buttons.reset();
    directions.fill(SDL_HAT_CENTERED);

    if (!IsAttached()) {
        pairHeld = pairReady = false;
        JoystickX = JoystickY = 0;
        JoystickPOV = -1;
        return false;
    }

    for (int i = 0; i < NumButtons; ++i)
        buttons[i] = SDL_GetJoystickButton(lpDIJoystick, i) != 0;

    if (controller) {
        static_assert(SDL_GAMEPAD_BUTTON_COUNT <= CONTROLLER_LT - CONTROLLER_BUTTON_BASE);
        for (int i = 0; i < SDL_GAMEPAD_BUTTON_COUNT; ++i) {
            auto button = static_cast<SDL_GamepadButton>(i);
            buttons[ControllerButton(button)] = SDL_GetGamepadButton(controller, button) != 0;
        }
        buttons[CONTROLLER_LT] = TriggerPressed(SDL_GetGamepadAxis(controller, SDL_GAMEPAD_AXIS_LEFT_TRIGGER), wasLT);
        buttons[CONTROLLER_RT] = TriggerPressed(SDL_GetGamepadAxis(controller, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER), wasRT);

        // Old configuration files store trigger axes as buttons appended after the physical ones.
        int legacy = NumButtons;
        if (legacy < MAX_RAW_JOYSTICKBUTTONS && rawAxes[SDL_GAMEPAD_AXIS_LEFT_TRIGGER])
            buttons[legacy++] = buttons[CONTROLLER_LT];
        if (legacy < MAX_RAW_JOYSTICKBUTTONS && rawAxes[SDL_GAMEPAD_AXIS_RIGHT_TRIGGER])
            buttons[legacy] = buttons[CONTROLLER_RT];

        JoystickX = StickAxis(SDL_GetGamepadAxis(controller, SDL_GAMEPAD_AXIS_LEFTX), deadzone);
        JoystickY = StickAxis(SDL_GetGamepadAxis(controller, SDL_GAMEPAD_AXIS_LEFTY), deadzone);

        Uint8 dpad = SDL_HAT_CENTERED;
        if (buttons[ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_UP)])    dpad |= SDL_HAT_UP;
        if (buttons[ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_DOWN)])  dpad |= SDL_HAT_DOWN;
        if (buttons[ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_LEFT)])  dpad |= SDL_HAT_LEFT;
        if (buttons[ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_RIGHT)]) dpad |= SDL_HAT_RIGHT;
        JoystickPOV = HatAngle(dpad);
        directions[static_cast<int>(PadDirectionSource::DPad)] = dpad;
        directions[static_cast<int>(PadDirectionSource::LeftStick)] = StickDirections(JoystickX, JoystickY);
        directions[static_cast<int>(PadDirectionSource::RightStick)] = StickDirections(
            StickAxis(SDL_GetGamepadAxis(controller, SDL_GAMEPAD_AXIS_RIGHTX), deadzone),
            StickAxis(SDL_GetGamepadAxis(controller, SDL_GAMEPAD_AXIS_RIGHTY), deadzone));
        UpdatePausePair();
        return true;
    }

    if (NumAxis >= 2) {
        JoystickX = StickAxis(SDL_GetJoystickAxis(lpDIJoystick, 0), deadzone);
        JoystickY = StickAxis(SDL_GetJoystickAxis(lpDIJoystick, 1), deadzone);
    }
    if (NumAxis >= 4)
        directions[static_cast<int>(PadDirectionSource::RightStick)] = StickDirections(
            StickAxis(SDL_GetJoystickAxis(lpDIJoystick, 2), deadzone),
            StickAxis(SDL_GetJoystickAxis(lpDIJoystick, 3), deadzone));
    // On unmapped six-axis pads the two triggers follow the two sticks.
    if (NumAxis >= 6) {
        buttons[CONTROLLER_LT] = TriggerPressed(SDL_GetJoystickAxis(lpDIJoystick, 4), wasLT);
        buttons[CONTROLLER_RT] = TriggerPressed(SDL_GetJoystickAxis(lpDIJoystick, 5), wasRT);
    }
    const Uint8 dpad = NumHats > 0 ? SDL_GetJoystickHat(lpDIJoystick, 0) : SDL_HAT_CENTERED;
    JoystickPOV = HatAngle(dpad);
    directions[static_cast<int>(PadDirectionSource::DPad)] = dpad;
    directions[static_cast<int>(PadDirectionSource::LeftStick)] = StickDirections(JoystickX, JoystickY);
    UpdatePausePair();
    return true;
}

void DirectJoystickClass::UpdatePausePair() {
    if (pausePair[0] < 0 || !buttons[pausePair[0]] || !buttons[pausePair[1]]) {
        pairReady = pairHeld = false;
        return;
    }
    const Uint64 now = SDL_GetTicks();
    if (!pairHeld) {
        pairHeld = true;
        pairStarted = now;
    }
    pairReady = now - pairStarted >= 600;
}

bool DirectJoystickClass::DirectionPressed(int binding) const {
    if (!IsPadDirectionBinding(binding))
        return false;
    if (binding >= FirstPadDiagonal) {
        constexpr Uint8 masks[] = {SDL_HAT_LEFTUP, SDL_HAT_RIGHTUP, SDL_HAT_LEFTDOWN, SDL_HAT_RIGHTDOWN};
        const int index = binding - FirstPadDiagonal;
        const auto mask = masks[index % 4];
        return (directions[index / 4] & mask) == mask;
    }
    if (binding >= PadAutomaticUpBinding) {
        const auto dir = binding == PadAutomaticUpBinding ? PadDirection::Up
            : static_cast<PadDirection>(binding - PadAutomaticUpBinding - 1);
        return AutomaticDirectionPressed(dir);
    }
    const int index = binding - MAX_JOYSTICKBUTTONS;
    return (directions[index / static_cast<int>(PadDirection::Count)] &
            directionBits[index % static_cast<int>(PadDirection::Count)]) != 0;
}

bool DirectJoystickClass::AutomaticDirectionPressed(PadDirection direction) const {
    const auto source = directions[static_cast<int>(PadDirectionSource::DPad)] ? PadDirectionSource::DPad : PadDirectionSource::LeftStick;
    return DirectionPressed(PadDirectionBinding(source, direction));
}

int DirectJoystickClass::PressedDirection() const {
    for (int binding = FirstPadDiagonal; binding <= LastPadBinding; ++binding)
        if (DirectionPressed(binding))
            return binding;
    for (int binding = MAX_JOYSTICKBUTTONS; binding < PadAutomaticUpBinding; ++binding)
        if (DirectionPressed(binding))
            return binding;
    return -1;
}

const char *DirectJoystickClass::DirectionName(int binding) {
    constexpr const char *names[] = {"D-pad Left", "D-pad Right", "D-pad Down", "D-pad Up",
                                     "LS Left", "LS Right", "LS Down", "LS Up",
                                     "RS Left", "RS Right", "RS Down", "RS Up"};
    static_assert(std::size(names) == static_cast<int>(PadDirectionSource::Count) * static_cast<int>(PadDirection::Count));
    constexpr const char *autoNames[] = {"D-pad/LS Up", "D-pad/LS Left", "D-pad/LS Right", "D-pad/LS Down"};
    constexpr const char *diagonals[] = {"D-pad Up-Left", "D-pad Up-Right", "D-pad Down-Left", "D-pad Down-Right",
                                         "LS Up-Left", "LS Up-Right", "LS Down-Left", "LS Down-Right",
                                         "RS Up-Left", "RS Up-Right", "RS Down-Left", "RS Down-Right"};
    if (!IsPadDirectionBinding(binding))
        return "";
    if (binding >= FirstPadDiagonal)
        return diagonals[binding - FirstPadDiagonal];
    return binding < PadAutomaticUpBinding ? names[binding - MAX_JOYSTICKBUTTONS] : autoNames[binding - PadAutomaticUpBinding];
}

bool DirectJoystickClass::ButtonPressed(int binding) const {
    if (!controller) {
        // Keep sensible out-of-the-box bindings for joysticks with no SDL controller mapping.
        switch (binding) {
            case ControllerButton(SDL_GAMEPAD_BUTTON_SOUTH):             binding = 0; break;
            case CONTROLLER_RT: if (NumAxis < 6) binding = 1; break;
            case CONTROLLER_LT: if (NumAxis < 6) binding = 2; break;
            case ControllerButton(SDL_GAMEPAD_BUTTON_NORTH):             binding = 3; break;
            case ControllerButton(SDL_GAMEPAD_BUTTON_WEST):             binding = 4; break;
            case ControllerButton(SDL_GAMEPAD_BUTTON_BACK):          binding = 8; break;
            case ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER):  binding = 5; break;
            case ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER): binding = 6; break;
            default: break;
        }
    }
    return binding >= 0 && binding < MAX_JOYSTICKBUTTONS && buttons[binding];
}

int DirectJoystickClass::PressedBinding() const {
    if (buttons[CONTROLLER_LT]) return CONTROLLER_LT;
    if (buttons[CONTROLLER_RT]) return CONTROLLER_RT;
    if (controller) {
        for (int i = 0; i < SDL_GAMEPAD_BUTTON_COUNT; ++i) {
            if (i == SDL_GAMEPAD_BUTTON_START || i == SDL_GAMEPAD_BUTTON_GUIDE ||
                (i >= SDL_GAMEPAD_BUTTON_DPAD_UP && i <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
                continue;
            if (buttons[CONTROLLER_BUTTON_BASE + i])
                return CONTROLLER_BUTTON_BASE + i;
        }
        return -1;
    }
    for (int i = 0; i < NumButtons; ++i)
        if (i != pauseButton && buttons[i])
            return i;
    return -1;
}

bool DirectJoystickClass::HasNintendoLayout() const {
    if (controller) {
        const auto type = SDL_GetGamepadType(controller);
        if (type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO) return true;
        return type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT ||
               type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT || type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
    }
    return false;
}

bool DirectJoystickClass::HasPlayStationLayout() const {
    if (controller) {
        const auto type = SDL_GetGamepadType(controller);
        return type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
    }
    return false;
}

PlayStationSymbol DirectJoystickClass::FaceButtonSymbol(int binding) const {
    if (binding < 0 || !HasPlayStationLayout())
        return PlayStationSymbol::None;

    constexpr std::pair<SDL_GamepadButton, PlayStationSymbol> faceButtons[] = {
        {SDL_GAMEPAD_BUTTON_SOUTH, PlayStationSymbol::Cross},
        {SDL_GAMEPAD_BUTTON_EAST, PlayStationSymbol::Circle},
        {SDL_GAMEPAD_BUTTON_WEST, PlayStationSymbol::Square},
        {SDL_GAMEPAD_BUTTON_NORTH, PlayStationSymbol::Triangle},
    };
    for (const auto &[button, symbol] : faceButtons) {
        if (binding == ControllerButton(button))
            return symbol;
        if (binding < MAX_RAW_JOYSTICKBUTTONS && rawButtons[button] == binding)
            return symbol;
    }
    return PlayStationSymbol::None;
}

const char *DirectJoystickClass::BindingName(int binding) const {
    if (controller && binding >= 0 && binding < MAX_RAW_JOYSTICKBUTTONS) {
        for (int i = 0; i < SDL_GAMEPAD_BUTTON_COUNT; ++i) {
            const auto btn = static_cast<SDL_GamepadButton>(i);
            if (rawButtons[btn] == binding) {
                binding = ControllerButton(btn);
                break;
            }
        }
    }
    if (HasNintendoLayout()) {
        switch (binding) {
            case ControllerButton(SDL_GAMEPAD_BUTTON_SOUTH): return "B";
            case ControllerButton(SDL_GAMEPAD_BUTTON_EAST): return "A";
            case ControllerButton(SDL_GAMEPAD_BUTTON_WEST): return "Y";
            case ControllerButton(SDL_GAMEPAD_BUTTON_NORTH): return "X";
            case ControllerButton(SDL_GAMEPAD_BUTTON_START): return "+";
            case ControllerButton(SDL_GAMEPAD_BUTTON_BACK): return "-";
            case ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER): return "L";
            case ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER): return "R";
            case CONTROLLER_LT: return "ZL";
            case CONTROLLER_RT: return "ZR";
            default: break;
        }
    }
    switch (FaceButtonSymbol(binding)) {
        case PlayStationSymbol::Cross:    return "\xad";
        case PlayStationSymbol::Circle:   return "\xae";
        case PlayStationSymbol::Square:   return "\xaf";
        case PlayStationSymbol::Triangle: return "\xb0";
        case PlayStationSymbol::None:     break;
    }
    if (HasPlayStationLayout()) {
        switch (binding) {
            case ControllerButton(SDL_GAMEPAD_BUTTON_START):
                return SDL_GetGamepadType(controller) == SDL_GAMEPAD_TYPE_PS3 ? "Start" : "Options";
            case ControllerButton(SDL_GAMEPAD_BUTTON_BACK):
                return SDL_GetGamepadType(controller) == SDL_GAMEPAD_TYPE_PS3 ? "Select" :
                       SDL_GetGamepadType(controller) == SDL_GAMEPAD_TYPE_PS5 ? "Create" : "Share";
            case ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_STICK):    return "L3";
            case ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_STICK):   return "R3";
            case CONTROLLER_LT:                                        return "L2";
            case CONTROLLER_RT:                                        return "R2";
            case ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER): return "L1";
            case ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER):return "R1";
            default: break;
        }
    }
    switch (binding) {
        case CONTROLLER_LT:                                         return "LT";
        case CONTROLLER_RT:                                         return "RT";
        case ControllerButton(SDL_GAMEPAD_BUTTON_SOUTH):             return "A";
        case ControllerButton(SDL_GAMEPAD_BUTTON_EAST):             return "B";
        case ControllerButton(SDL_GAMEPAD_BUTTON_WEST):             return "X";
        case ControllerButton(SDL_GAMEPAD_BUTTON_NORTH):             return "Y";
        case ControllerButton(SDL_GAMEPAD_BUTTON_START):
            if (controller && SDL_GetGamepadType(controller) == SDL_GAMEPAD_TYPE_XBOX360)
                return "Start";
            return "Menu";
        case ControllerButton(SDL_GAMEPAD_BUTTON_BACK):
            if (controller && SDL_GetGamepadType(controller) == SDL_GAMEPAD_TYPE_XBOX360)
                return "Back";
            return "View";
        case ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_STICK):     return "LS click";
        case ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_STICK):    return "RS click";
        case ControllerButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER):  return "LB";
        case ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER): return "RB";
        default: break;
    }
    if (binding >= CONTROLLER_BUTTON_BASE && binding < CONTROLLER_BUTTON_BASE + SDL_GAMEPAD_BUTTON_COUNT)
        return SDL_GetGamepadStringForButton(static_cast<SDL_GamepadButton>(binding - CONTROLLER_BUTTON_BASE));
    return nullptr;
}

int DirectJoystickClass::MenuBinding(MenuPadButton action) const {
    if (controller) {
        switch (action) {
            case MenuPadButton::Select: return ControllerButton(HasNintendoLayout() ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH);
            case MenuPadButton::Back:   return ControllerButton(HasNintendoLayout() ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST);
            // In Credits the south button advances and the east button goes back.
            case MenuPadButton::CreditsForward: return ControllerButton(SDL_GAMEPAD_BUTTON_SOUTH);
            case MenuPadButton::CreditsBack:    return ControllerButton(SDL_GAMEPAD_BUTTON_EAST);
            case MenuPadButton::Remove: return ControllerButton(SDL_GAMEPAD_BUTTON_NORTH);
            case MenuPadButton::Pause:  return pauseButton;
            case MenuPadButton::View:   return ControllerButton(SDL_GAMEPAD_BUTTON_BACK);
            // Follow the printed X and Y on Nintendo pads, as we do for A and B.
            case MenuPadButton::Erase:  return ControllerButton(HasNintendoLayout() ? SDL_GAMEPAD_BUTTON_NORTH : SDL_GAMEPAD_BUTTON_WEST);
            case MenuPadButton::Space:  return ControllerButton(HasNintendoLayout() ? SDL_GAMEPAD_BUTTON_WEST : SDL_GAMEPAD_BUTTON_NORTH);
            case MenuPadButton::Submit:
                if (SDL_GamepadHasAxis(controller, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER))
                    return CONTROLLER_RT;
                // A pad with no trigger can still submit using the right shoulder.
                if (SDL_GamepadHasButton(controller, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER))
                    return ControllerButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
                return -1;
        }
    }
    switch (action) {
        case MenuPadButton::CreditsForward:
        case MenuPadButton::Select: return RAW_ENTER;
        case MenuPadButton::CreditsBack:
        case MenuPadButton::Back:   return RAW_BACK;
        case MenuPadButton::Remove: return RAW_DELETE;
        case MenuPadButton::View:   return NumButtons > 8 ? 8 : 6;
        case MenuPadButton::Erase:  return NumButtons > 4 ? RAW_DELETE : 2;
        case MenuPadButton::Space:  return 3;
        case MenuPadButton::Submit:
            if (NumAxis >= 6) return CONTROLLER_RT;
            // Leave Start, Select, and the four face shortcuts available.
            return NumButtons >= 6 ? 5 : (NumButtons == 5 ? 2 : -1);
        case MenuPadButton::Pause:  return pauseButton;
    }
    return RAW_BACK;
}

bool DirectJoystickClass::MenuButtonPressed(MenuPadButton action) const {
    // Menu bindings already describe this pad. The gameplay fallback for
    // unmapped RT is raw button 1, which means Back in the console.
    if (action == MenuPadButton::Pause)
        return ButtonStartPressed();
    const int binding = MenuBinding(action);
    return binding >= 0 && buttons[binding];
}

bool DirectJoystickClass::ButtonEnterPressed() const {
    return MenuButtonPressed(MenuPadButton::Select);
}

bool DirectJoystickClass::ButtonEscapePressed(MenuPadButton action) const {
    if (controller && buttons[ControllerButton(SDL_GAMEPAD_BUTTON_BACK)])
        return true;
    return MenuButtonPressed(action);
}

bool DirectJoystickClass::ButtonDeletePressed() const {
    return buttons[MenuBinding(MenuPadButton::Remove)];
}

bool DirectJoystickClass::ButtonStartPressed() const {
    return pauseButton >= 0 ? buttons[pauseButton] : pairReady;
}
