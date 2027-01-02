// File : DX8Input.hpp

// --------------------------------------------------------------------------------------
//
// Handle keyboard, mouse and controller input
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _DX8INPUT_HPP_
#define _DX8INPUT_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "DX8Joystick.hpp"

#include <bitset>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr int MAX_MOUSEBUTTONS = 4;
constexpr int DINPUT_BUFFERSIZE = 32;
constexpr int MAX_KEYS = 256;

#define KeyDown(Taste) (TastaturPuffer[SDL_GetScancodeFromKey(Taste, nullptr)] > 0)
#define KeyCode(Taste) (static_cast<int>(SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(Taste), SDL_KMOD_NONE, false)))

// ForceFeedback Effects
//
enum {
  FFE_SMALLRUMBLE = 0,
  FFE_MEDIUMRUMBLE = 1,
  FFE_BIGRUMBLE = 2,
  FFE_BLITZ = 3
};

constexpr int MAX_JOYSTICKS = 4;

constexpr int CONTROLTYPE_KEYBOARD = 0;
constexpr int CONTROLTYPE_JOY = 1;
constexpr int CONTROLTYPE_AUTO = 2;

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// DirectInput Class
// --------------------------------------------------------------------------------------

class DirectInputClass {
  private:
#if defined(GCW)
    int InternalJoystickIndex;  // If the system has built-in joystick controls,
#endif                          // GCW
                                // this is their index, -1 otherwise.
  public:
    int JoysticksFound;
    DirectJoystickClass Joysticks[MAX_JOYSTICKS];

#if 0
    int MausX;  // Coordinates of
    int MausY;  // The mouse and its buttons
    std::bitset<MAX_MOUSEBUTTONS> MausButtons;
#endif

    DirectInputClass();   // Constructor
    ~DirectInputClass();  // Destructor

    bool Init();                      // Initialize DirectInput
    void Exit();                      // Ending DirectInput
    bool UpdateTastatur();            // Retrieve keys and store them in the buffer
#if 0
    bool UpdateMaus(bool gepuffert);  // Mouse queries buffered/unbuffered
    void AcquireKeyboard();           // Acquisition of Keyboard
#endif
    bool AreAllKeysReleased() const;  // Check if no button is pressed anymore
    bool AnyKeyDown() const;
    bool AnyButtonDown() const;
    void UpdateJoysticks();
    void RefreshJoysticks();
    void AssignPlayerJoysticks();
    void CyclePlayerJoystick(int player, int steps = 1);
    const DirectJoystickClass *GetJoystick(int slot) const;
    bool AnyPauseButtonDown() const;
    int NextJoystick(int after) const;
    const DirectJoystickClass &MenuJoystick() const;
    const char *MapButtonToString(int joy_idx, int button);  // Returns char string "1" for button 0, etc..
                                                       // But when used on GCW Zero's internal controls
                                                       // (or other special cases) will return the custom
                                                       // string for the devices's buttons ("X", "Select", etc)

#if defined(GCW)
    // If the system has built-in joystick controls, this is their index. 0 is default.
    // On embedded systems like GCW Zero, this is set to the device's internal controls
    // so that a player is never 'locked out' and also so the game is not dependent on
    // the system always setting the internal controls to device index 0. Likely useful on other devices, too. -DKS
    int GetInternalJoystickIndex() { return InternalJoystickIndex; }

    // On GCW Zero, Main menu button is permanently mapped to START (button 5):
    int GetInternalJoystickMainMenuButton() { return 5; }

    bool InternalJoystickMainMenuButtonDown();
#endif  // GCW
    int NumberOfKeys;
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern DirectInputClass DirectInput;
extern const bool *TastaturPuffer;

#endif
