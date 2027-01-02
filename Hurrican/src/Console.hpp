// File : Console.hpp

// --------------------------------------------------------------------------------------
//
// Console Class for Hurrican
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _CONSOLE_HPP_
#define _CONSOLE_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "DX8Font.hpp"
#include "DX8Input.hpp"
#include "DX8Sprite.hpp"
#include "Globals.hpp"

#include <array>
#include <bitset>
#include <deque>
#include <string>

// The same physical key opens and closes the console with or without Shift.
constexpr int ConsoleKeyIndex = SDL_SCANCODE_GRAVE;

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

// DKS - Compensating for larger line spacing, which was too tight originally and allowed
//      only for small non-block cursor indicator:
//constexpr int MAX_LINES = 20;  // Number of lines in the console
constexpr int MAX_LINES = 16;  // Number of lines in the console
constexpr int MAX_CHARS = 90;  // Number of characters per line

// --------------------------------------------------------------------------------------
// Console class
// --------------------------------------------------------------------------------------

class ConsoleClass {
  private:
    float its_Alpha;                  // Current alpha value of the console
    float Fade;                       // Fade in or out?
    DirectGraphicsSprite ConsoleGFX;  // Graphics of the console
    bool Activate;                    // Activation button pressed or not
    char Text[MAX_LINES][MAX_CHARS];  // Text in the console
    char Buffer[MAX_CHARS]{};
    size_t cursor = 0;
    std::bitset<512> Pressed;
    std::deque<std::string> history;
    size_t historyIndex = 0;
    std::string draft;
    size_t draftCursor = 0;
    int selectedKey = 10;
    bool mouseActive = false;
    bool keyboardVisible = false;
    int activePad = -1;
    struct RepeatKey {
        int held = 0;
        Uint64 repeatAt = 0;
        bool Pressed(int key, Uint64 now);
    };
    struct PadInput {
        RepeatKey navigation, arrow, erase;
        bool confirmHeld = true;
        bool cancelHeld = true;
        bool spaceHeld = true;
        bool submitHeld = true;
    };
    std::array<PadInput, MAX_JOYSTICKS> padInputs{};
    struct StartPress {
        enum Phase { Idle, PauseOnRelease, Holding, Consumed };
        Phase phase = Idle;
        Uint64 since = 0;
    };
    std::array<StartPress, MAX_JOYSTICKS> startPress{};
    bool pauseRequested = false;

    void Recall(int step);
    void EnterKey(int key);
    void MoveSelection(int direction);
    void DrawKeyboard();
    void CheckController();

    bool CheckCheat();
    int GetIntFromBuffer(int index);

    inline bool CONSOLE_COMMAND(const char* command);
    inline bool CONSOLE_COMMAND_ARG(const char* command, int len);

  public:
    bool Active;        // Are you active right now?
    bool Showing;       // Just displayed?
    bool RenderBinary;  // Render anything as 0 and 1 (Fun only)

    ConsoleClass();   // Initialize menu and load graphics
    ~ConsoleClass();  // Releasing Menu

    // DKS - ConsoleClass is now a static global, instead of dynamically allocated
    //      pointer, so moved the loading of sprites from its constructor to this new
    //      function:
    void LoadSprites();
    void PollToggle();
    void HandleEvent(const SDL_Event &event);
    bool MouseActive() const { return mouseActive; }
    bool PauseRequested() const { return pauseRequested; }
    bool UsingStartSelect(int slot) const {
        return slot >= 0 && slot < MAX_JOYSTICKS &&
               (startPress[slot].phase == StartPress::Holding || startPress[slot].phase == StartPress::Consumed);
    }

    void ShowConsole();    // Showing menu
    void Open();           // Open
    void Hide();           // Hidden
    void CheckInput();     // Has anything been entered?
    void CheckCommands();  // Text to press Enter Check
    void ScrollUp();       // Scroll up a line
    bool DoConsole();      // Doing everything console =)

    void print(const std::string &output);
    void print(const char *output);
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern ConsoleClass Console;

#endif
