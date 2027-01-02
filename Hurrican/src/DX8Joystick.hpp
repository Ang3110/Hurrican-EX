// File : DX8Joystick.h

// --------------------------------------------------------------------------------------
//
// Joystick class
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _DX8JOYSTICK_HPP_
#define _DX8JOYSTICK_HPP_

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr int MAX_RAW_JOYSTICKBUTTONS = 128;
constexpr int CONTROLLER_BUTTON_BASE = MAX_RAW_JOYSTICKBUTTONS;
constexpr int CONTROLLER_LT = CONTROLLER_BUTTON_BASE + 32;
constexpr int CONTROLLER_RT = CONTROLLER_LT + 1;
constexpr int MAX_JOYSTICKBUTTONS = CONTROLLER_RT + 1;
// Stick displacement is measured on a 0..1000 scale.
constexpr int MinStickDeadzone = 100;
constexpr int DefaultStickDeadzone = 500;
constexpr int MaxStickDeadzone = 900;

enum class PadDirection { Left, Right, Down, Up, Count };
enum class PadDirectionSource { DPad, LeftStick, RightStick, Count };
enum class RumbleStrength { Off, Low, Medium, High, Count };
enum class PlayStationSymbol { None, Cross, Circle, Square, Triangle };

constexpr int PadDirectionBinding(PadDirectionSource source, PadDirection direction) {
    return MAX_JOYSTICKBUTTONS + static_cast<int>(source) * static_cast<int>(PadDirection::Count) + static_cast<int>(direction);
}

// Existing profiles can use D-pad or stick Up as a single Jump binding.
constexpr int PadAutomaticUpBinding = PadDirectionBinding(PadDirectionSource::Count, PadDirection::Left);

constexpr int AutomaticPadBinding(PadDirection direction) {
    return direction == PadDirection::Up ? PadAutomaticUpBinding : PadAutomaticUpBinding + 1 + static_cast<int>(direction);
}

// Append the diagonals after all historical button and direction codes.
enum class PadDiagonal { UpLeft, UpRight, DownLeft, DownRight, Count };
constexpr int FirstPadDiagonal = AutomaticPadBinding(PadDirection::Down) + 1;
constexpr int PadDiagonalBinding(PadDirectionSource source, PadDiagonal direction) {
    return FirstPadDiagonal + static_cast<int>(source) * 4 + static_cast<int>(direction);
}
constexpr int LastPadBinding = PadDiagonalBinding(PadDirectionSource::RightStick, PadDiagonal::DownRight);
constexpr bool IsPadDirectionBinding(int binding) {
    return binding >= MAX_JOYSTICKBUTTONS && binding <= LastPadBinding;
}

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "SDL_port.hpp"
#include <SDL3/SDL_gamepad.h>
constexpr int ControllerButton(SDL_GamepadButton button) {
    return CONTROLLER_BUTTON_BASE + button;
}

#include <array>
#include <bitset>
#include <string>

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Joystick class
// --------------------------------------------------------------------------------------

enum class MenuPadButton { Select, Back, Remove, Pause, CreditsForward, CreditsBack, View, Erase, Space, Submit };

class DirectJoystickClass {
  private:
    LPDIRECTINPUTDEVICE8 lpDIJoystick;  // Joystick Device Interface

    SDL_Gamepad *controller = nullptr;
    SDL_JoystickID instance = 0;
    std::array<int, SDL_GAMEPAD_BUTTON_COUNT> rawButtons{};
    std::bitset<SDL_GAMEPAD_AXIS_COUNT> rawAxes;
    int NumButtons;                             // How many buttons joystick supports
    int NumAxis;                                // How many axis joystick supports
    // Without a mapped Start button, pause with a deliberate two-button hold.
    int pauseButton = -1;
    std::array<int, 2> pausePair = {-1, -1};
    Uint64 pairStarted = 0;
    bool pairHeld = false;
    bool pairReady = false;
    void UpdatePausePair();
    int NumHats;                                // How many hats joystick supports

    bool CanForceFeedback;
    std::array<Uint8, static_cast<int>(PadDirectionSource::Count)> directions{};

  public:
    bool Active;
    int JoystickX;                              // Joystick x coordinates
    int JoystickY;                              // Joystick y coordinates
    int JoystickPOV;                            // D-pad or hat direction
    std::string JoystickName;                   // Joystick product name

    DirectJoystickClass();
    ~DirectJoystickClass();

    void ForceFeedbackEffect(int nr, RumbleStrength strength, float intensity = 1.0f) const;
    void StopForceFeedbackEffect(int nr) const;

    bool Init(SDL_JoystickID joy);
    void RefreshBindings();

    void Exit(int joy);

    bool Update(float deadzone);

    bool AnyButtonDown() const { return buttons.any(); }
    bool ButtonPressed(int binding) const;
    int PressedBinding() const;
    int PressedDirection() const;
    bool DirectionPressed(int binding) const;
    bool AutomaticDirectionPressed(PadDirection direction) const;
    static const char *DirectionName(int binding);
    bool HasControllerMapping() const;
    bool IsAttached() const;
    SDL_JoystickID Instance() const { return instance; }
    bool HasNintendoLayout() const;
    bool HasPlayStationLayout() const;
    PlayStationSymbol FaceButtonSymbol(int binding) const;
    const char *BindingName(int binding) const;

    // DKS-Added these three for better joystick support, esp in menus
    // Returns true if button(s) serving as Enter key  are pressed (For menus)
    int MenuBinding(MenuPadButton action) const;
    bool MenuButtonPressed(MenuPadButton action) const;
    bool ButtonEnterPressed() const;

    // Returns true if button(s) serving as Escape key are pressed (For menus)
    bool ButtonEscapePressed(MenuPadButton action = MenuPadButton::Back) const;

    // Returns true if button(s) serving as Delete key are pressed (For menus, esp. button mapping menu)
    bool ButtonDeletePressed() const;

    // Returns true if button(s) serving as Start key are pressed (For game)
    bool ButtonStartPressed() const;
    std::array<int, 2> PauseButtons() const { return pausePair; }

  private:
    std::bitset<MAX_JOYSTICKBUTTONS> buttons;
};
#endif
