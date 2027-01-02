// File : Gameplay.hpp

// --------------------------------------------------------------------------------------
//
// Main game loop
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _GAMEPLAY_HPP_
#define _GAMEPLAY_HPP_

#include "DX8Sprite.hpp"
#include "LoadProgress.hpp"
#include "Tileengine.hpp"

#include <string>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

enum {
  DETAIL_LOW = 0,      // Everything is totally cheap
  DETAIL_MEDIUM = 1,   // animated water for this
  DETAIL_HIGH = 2,     // Detailed lightning, lighting effects and lightmaps
  DETAIL_MAXIMUM = 3   // Shock wave
};

// --------------------------------------------------------------------------------------
// Functional prototypes
// --------------------------------------------------------------------------------------

void InitNewGame();                        // Initialize a new game
void OfferTutorialLesson(int player, int lesson, float distanceSquared);
void InitNewGameLevel();                   // Prepare everything for the level start in Stage NR
void GameLoop();                           // Main gameplay loop
void ShakeScreen(float strength, float worldX, float worldY, bool rumble = false);
void StageClear(bool PlaySong = true);         // Getting players out of the level
enum class CoopGateSide { None, Left, Right, Top, Bottom };
bool IsTutorialPipe(int destination, int action);
bool CoopNeedsPartner();
bool CoopPlayerReady(const PlayerClass &player);
void WaitForCoopPartner(int player, CoopGateSide side = CoopGateSide::None, float limit = 0.0f);
void HoldCoopLiftForBoss();
bool CoopLiftWaitingForBoss();
void RecordPowerBlock(PlayerClass *finder);
void SummaryScreen();                      // Summary of the level
bool LoadConfig();                         // Loading configurations
void SaveConfig();                         // Save configurations
void CreateDefaultControlsConfig(int player);  // Load per-player default controls configuration
void CreateDefaultConfig();                // Creating Default Configurations
void DisplayLoadInfo(LoadFrame frame = LoadFrame::Item);
bool NewDemo(const char Filename[]);           // Recording a new demo
void RecordDemo();                         // Ensure player input
bool LoadDemo(const char Filename[]);          // Loading demo
void PlayDemo();                           // The demo is running
void EndDemo();                            // The demo stops
void LeaveGameLoop();                      // Exit the game loop
void ScrolltoPlayeAfterBoss();             // The name is program
void ShowGameOver();
const char *convertText(const char *text);
PlayerClass *ChooseAim();

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern GameStateEnum SpielZustand;
extern bool DEMOPlaying;
extern bool NochKeinFullScreen;

//----- external variables to make screen wobble (e.g. spider bomb)

extern int MAX_LEVELS;
extern int NUMPLAYERS;
extern float FahrstuhlPos;   // Only in the elevator level
extern float ScreenWinkel;  // Current screen tilt around the Z axis during the pillar sequence
extern float WarningCount;  // Warning overlay timer
extern bool RunningTutorial;
extern int options_Detail;
extern bool StopStageMusicAtStart;
extern bool JoystickFound;
extern bool ShowSummary;
extern bool FlugsackFliesFree;
extern int DisplayHintNr;

extern const float ShockWaveX;
extern const float ShockWaveY;

extern std::string StageReihenfolge[256];

#endif
