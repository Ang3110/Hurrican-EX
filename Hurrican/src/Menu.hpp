// File : Menu.hpp

// --------------------------------------------------------------------------------------
//
// Menu class for the
// Hurrican Hauptmenu
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _MENU_HPP_
#define _MENU_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include <vector>
#include <utility>
#include "DX8Sprite.hpp"
#include "Globals.hpp"
#include "LoadProgress.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr int MAX_STARS = 300;                   // Number of scrolling stars in the background
constexpr int MAX_HIGHSCORES = 10;               // Number of highscore entries
constexpr int MAX_SAVEGAMES = 10;                // Number of Savegame Slots
constexpr int MAX_COLORS = 99 + MAX_HIGHSCORES;  // Number of Blink Colors in the Highscore

// ----- Defines for the Menu Conditions

enum {
  MENUZUSTAND_MAINMENU = 0,
  MENUZUSTAND_STARTGAME = 1,
  MENUZUSTAND_VOLUMES = 2,
  MENUZUSTAND_TUTORIAL = 6,
  MENUZUSTAND_PLAYERCOUNT = 7,
  MENUZUSTAND_SELECTSKILL = 8,
  MENUZUSTAND_LOADGAME = 9,
  MENUZUSTAND_SAVEGAME = 10,
  MENUZUSTAND_ENTERNAME = 11,
  MENUZUSTAND_LANGUAGE = 12,
  MENUZUSTAND_TASTEN = 13,
  MENUZUSTAND_BUTTONS = 14,
  MENUZUSTAND_DISPLAY = 15,
  MENUZUSTAND_SOUND_OPTIONS
};

// ----- Defines for the individual menu points

enum {
  MENUPUNKT_STARTGAME = 0,
  MENUPUNKT_CONTINUEGAME = 1,
  MENUPUNKT_VOLUMES = 2,
  MENUPUNKT_HIGHSCORES = 3,
  MENUPUNKT_CREDITS = 4,
  MENUPUNKT_END = 5
};

// DKS - Added missing defines (In the correct order!) for VOLUMES sub-menu, a.k.a. PREFERENCES sub-menu

enum {
  MENUPUNKT_VOLUMES_SOUND,
  MENUPUNKT_VOLUMES_TASTEN,
  MENUPUNKT_VOLUMES_LANGUAGE,
  MENUPUNKT_VOLUMES_DETAILS,
  MENUPUNKT_VOLUMES_DISPLAY
};

enum {
  SOUND_EFFECTS_ROW, SOUND_MUSIC_ROW, SOUND_MENU_ROW, SOUND_ROW_COUNT
};

enum {
  DISPLAY_MODE = 0,
  DISPLAY_ASPECT,
  DISPLAY_SPLITSCREEN_TYPE,
  DISPLAY_RESOLUTION,
  DISPLAY_VSYNC,
  DISPLAY_TEXTURE_FILTERING,
  DISPLAY_CRT_FILTER,
  DISPLAY_BRIGHTNESS,
  DISPLAY_APPLY,
  DISPLAY_LAST = DISPLAY_APPLY
};

// DKS - Controls-reconfiguration menu: (Menu "tasten")

enum {
  MENU_TASTEN_DEFAULTS_LINE = 0,
  MENU_TASTEN_PLAYER_LINE = 1,
  MENU_TASTEN_TYPE_LINE = 2,
  MENU_TASTEN_RUMBLE_LINE = 3,
  MENU_TASTEN_SENSITIVITY_LINE,
  MENU_TASTEN_NUM_NON_CONTROLS,  // Number of non-controls lines (before assignable controls begin)
  MENU_TASTEN_NUM_CONTROLS = MAX_AKTIONEN - RetiredWeaponSlots,     // Number of assignable-controls lines
  MENU_TASTEN_NUM_LINES = (MENU_TASTEN_NUM_CONTROLS + MENU_TASTEN_NUM_NON_CONTROLS)
};

// --------------------------------------------------------------------------------------
// Structures
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Structure of a star in the background
// --------------------------------------------------------------------------------------

struct StarStruct {
    float Count;    // Counter from 0 to 2 PI
    float Abstand;  // Distance from centre
    int Ebene;      // Plane (brightness) = rotational speed
};

// --------------------------------------------------------------------------------------
// Structure for storing a high-score entry
// --------------------------------------------------------------------------------------

// DKS - Changed size of Name[] char array from 30 to 32 here, to reflect actual padding
//      that always occurred inside the struct. Also changed data types to explicitly
//      match their original binary representation to make loading/saving files robust.
struct HighscoreStruct {
    char Name[32];  // Name
    int32_t Score;  // Points
    int32_t Stage;  // Level
    int32_t Skill;  // Difficulty
    int32_t Pruefsumme;
};

static_assert(sizeof(HighscoreStruct) == 48, "Size of HighscoreStruct is wrong");

// --------------------------------------------------------------------------------------
// Structure for storing and loading a savegame
// --------------------------------------------------------------------------------------

// DKS - Made data types explicitly represent their binary size
//      to make loading/saving files more robust:
struct SavegameStruct {
    char Name[40];                     // Name of Savegame
    float Energy[2];                   // Energy
    float Armour[2];                   // Wheel Energy
    float Shield[2];                   // Another shield?
    float AutoFire[2];                 // Still a permanent fire?
    float RiesenShot[2];               // Are you still a large buffet?
    int32_t Players;                   // Player count
    int32_t Score;                     // Points of the player
    int32_t Stage;                     // Current level
    int32_t Skill;                     // 0 = easy, 1 = medium, 2 = hard
    int32_t NewStage;                  // New level
    int32_t CollectedDiamonds;         // Number of gemstones collected
    int32_t Lives[2];                  // How many more lives?
    int32_t SelectedWeapon[2];         // Selected weapon
    int32_t CurrentWeaponLevel[2][4];  // Current level of weapons 1-4
    int32_t CollectedPowerUps[2][4];   // Collected Powerups of Weapons 1-4
    int32_t NextWeaponLevel[2][4];     // Next weapon level of weapons 1-4
    int32_t BlitzLength[2];            // Length of flash
    int32_t PowerLines;                // Number of Powerlines
    int32_t Grenades;                  // Number of shells
    int32_t SmartBombs;                // Number of smart bombs (pressure waves)
    int32_t Pruefsumme;                // Checksum for the Savegames
};

static_assert(sizeof(SavegameStruct) == 240, "Size of SavegameStruct is wrong");

// --------------------------------------------------------------------------------------
// Menu class
// --------------------------------------------------------------------------------------

class MenuClass {
  private:
    int Sprachgrafik;                      // Which Menu Graphics to Use?
    float xpos, ypos;                      // Position of the menu
    float ScrollPos;                       // Scrolling position of the background
    int BlinkOffset;                       // Offset of high-score flashing
    float BlinkCounter;                    // Offset of the Blinkcounter
    int CreditsOffset;                     // Offset of credits in the StringArray
    float CreditsPosition;                 // Offset of credits on the screen
    bool creditsFastForward = false;
    bool AuswahlPossible = false;                  // Possible choice?
    float ShowLanguageInfoCounter;         // How long is the window displayed with information about the language file?
    LoadProgress loading;
    DisplaySettings pendingDisplay;
    const char *displayStatus = nullptr;
    Uint64 displayStatusStarted = 0;
    bool showVsyncWarning = false;
    int volumeAdjustmentDirection = 0;
    Uint64 volumeAdjustmentTime = 0;
    int lastMenuJoystick = -1;
    // Capture a track on mouse-down so dragging across other controls cannot
    // change the selected row or player until release.
    struct MenuPointer {
        glm::ivec2 window{}, press{}, dragPosition{};
        uint64_t heldNavigation = 0;
        glm::vec2 hit{};
        bool visible = true;
        bool moved = false, pressed = false, held = false, back = false;
        int wheelRow = -1, wheelPlayer = -1;
        glm::vec4 wheelBounds{};
        std::vector<std::pair<glm::ivec2, float>> wheelEvents;
        float wheelRemainder = 0;
        int row = -1, player = -1;
        float trackLeft = 0, trackWidth = 0;
        bool dragging = false;

        void Target(int index, float left, float top, float right, float height,
                    int column = -1, float barLeft = 0, float barWidth = 0, bool wheelOption = false);
        void ClearWheelFocus();
        void Scroll(glm::ivec2 position, float amount);
        int WheelSteps(int selectedRow, int selectedPlayer);
        void Hide();
        void Move(glm::ivec2 position);
    } mouse;
    void AdjustSlider(float fraction);
    void UpdateMenu();
    const DirectJoystickClass *remapJoystick = nullptr;
    SDL_JoystickID remapInstance = 0;

    StarStruct Stars[MAX_STARS];              // Background stars
    SavegameStruct Savegames[MAX_SAVEGAMES];  // The Savegames (for Load Game)

    DirectGraphicsSprite MenuStar;   // Star in the background
    DirectGraphicsSprite MenuTitel;  // Hurrican lettering
    DirectGraphicsSprite MenuNebel;  // Fog background of the menu
    DirectGraphicsSprite MenuGfx;    // Graphics for the menu
    DirectGraphicsSprite MenuKasten[2];
    DirectGraphicsSprite Skills;

  public:
    // DKS - These are now members here instead of being globals in Main.cpp:
    DirectGraphicsSprite LoadingScreen;  // Splash Screen in Fullscreen
    DirectGraphicsSprite LoadingBar;     // Progress bar

    std::vector<HighscoreStruct> Highscores;
    size_t firstScoreRow = 0;

    int AktuellerPunkt;    // Currently Selected Menu Point
    int AktuellerZustand;  // Current menu sub-item
    int CurrentPlayer = 0;
    int pendingDirection = -1;

    int NewScore;                        // New Points
    int NewStage;                        // New stage
    int NewSkill;                        // New skill
    std::string NewName;
    char nameLetter = 0;
    int lastNameKey = -1;
    bool control_reassignment_occuring;  // For button/button configuration

    float Rotation;   // Rotation degree
    int RotationDir;  // Rotation direction

    explicit MenuClass(bool mouseActive = true);   // Initialize menu and load graphics
    ~MenuClass() = default;  // Releasing Menu

    void ShowMenuBack();            // Background of the menu
    void ShowMenu();                // Showing menu
    int PendingBrightnessGain() const { return pendingDisplay.BrightnessGain(); }
    void DoMenu();                  // Doing anything concerning the menu =)
    void HandleEvent(const SDL_Event &event);
    bool MouseActive() const { return mouse.visible; }
    void LoadSavegames();           // Filling Savegame Structs with Data
    void ShowSavegames(int Highlight);  // View available Savegames
    void LoadHighscore();           // Loading high score list
    void SubmitScore(const std::string &name);
    void SaveHighscore();           // Save high score list
    void ResetHighscore();          // High score resetting
    void ShowLanguageInfo();        // View information from the language file
    void CheckForNewHighscore();
    void StartProgressBar(int items) { loading.start(items); }
    bool UpdateLoadingProgress(LoadFrame frame) { return loading.advance(frame, SDL_GetTicks()); }
    void DrawProgressBar();

#ifndef NDEBUG
    int ItemsLoaded() const { return loading.itemsLoaded(); }
#endif
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern MenuClass *pMenu;

#endif
