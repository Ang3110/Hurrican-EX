// File : Player.hpp

// --------------------------------------------------------------------------------------
//
// Functions for the player
// Edit key input and animate players accordingly, etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _PLAYER_HPP_
#define _PLAYER_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "DX8Graphics.hpp"
#include "DX8Input.hpp"
#include "DX8Sprite.hpp"
#include "GegnerClass.hpp"

#include <array>
#include <bitset>
#include <cstdint>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr float PLAYER_MOVESPEED = 20.0f;                     // Player Speed
constexpr float PLAYER_ANIMSPEED = 0.4f;                      // Speed of the single animations
constexpr float PLAYER_MAXJUMP = 124.0f;                      // Highest jump in pixels
constexpr float PLAYER_MAXJUMPSPEED = 43.0f;                  // Fastest movement when jumping/falling
constexpr float PLAYER_JUMPADDSPEED = 12.5f;                  // Spring-Manipulation
constexpr float PLAYER_ICESPEED = (PLAYER_MOVESPEED / 5.0f);  // Speed on the ice
constexpr float PLAYER_ICESSLOWDOWN = 0.995f;                 // Change in speed when "Leaking out" on the ice

constexpr int PLAYER_MAXEXTRAS = 9;  // Maximum number of grenades/powerlines

// frames
constexpr int PLAYERANIM_IDLE = 0;
constexpr int PLAYERANIM_RAD_ENDE = 7;     // Anzah of the Wheel Animation Phases
constexpr int PLAYERANIM_RUN_END = 18;     // End of the Run Animation
constexpr int PLAYERANIM_BLITZ_ENDE = 25;  // End of all-round flash animation
constexpr int PLAYERANIM_JUMP_END = 7;     // End of Jump Animation
constexpr int PLAYERANIM_PISSEN = 0;       // Idle animation

constexpr float PLAYER_FLUGSACKSPEED = 4.0f;  // Flying speed on a flight drone

// New Frames
constexpr int FRAMES_IDLE = 19;
constexpr int PLAYER_FRAME_WIDTH = 70;
constexpr int PLAYER_FRAME_HEIGHT = 80;
constexpr int FRAMES_RUN = 20;
constexpr int FRAMES_JUMP = 12;
constexpr int FRAMES_SURROUND = 36;
constexpr int FRAMES_DUCKEN = 4;

constexpr float PLAYER_RAD_SPEED = 0.5f;    // Speed of wheel animation
constexpr float PLAYER_BLITZ_SPEED = 0.5f;  // Speed of Flash Animation
constexpr float PLAYER_BLITZ_START = 4.0f;  // Time it takes to be able to flash
constexpr float PLAYER_BEAM_MAX = 160.0f;   // Maximum rechargeable beam strength
constexpr float PLAYER_SHOTDELAY = 1.8f;    // Delay in normal shooting
constexpr float BLITZ_POWER = 4.0f;         // What does the lightning take off?

//----- Definitions of Action Keys

enum {
  AKTION_LINKS = 0,
  AKTION_RECHTS = 1,
  AKTION_DUCKEN = 2,
  AKTION_OBEN = 3,
  AKTION_UNTEN = 4,
  AKTION_JUMP = 5,
  AKTION_SHOOT = 6,
  AKTION_BLITZ = 7,
  AKTION_POWERLINE = 8,
  AKTION_GRANATE = 9,
  AKTION_SMARTBOMB = 10,
  AKTION_WAFFEN_CYCLE = 11,
  // Leave the three former direct-selection slots in saved controls and demos.
  AKTION_WAFFEN_PREV = 15,
  ACTION_SUMMARY,
  ACTION_LOOK_LEFT,
  ACTION_LOOK_RIGHT,
  MAX_AKTIONEN
};

constexpr int RetiredWeaponSlots = AKTION_WAFFEN_PREV - AKTION_WAFFEN_CYCLE - 1;
constexpr bool IsRetiredWeaponSlot(int action) {
    return action > AKTION_WAFFEN_CYCLE && action < AKTION_WAFFEN_PREV;
}

constexpr bool IsDirectionalAction(int action) {
    return action >= AKTION_LINKS && action <= AKTION_UNTEN;
}

constexpr PadDirection DefaultPadDirection(int action) {
    constexpr PadDirection defaults[] = {PadDirection::Left, PadDirection::Right, PadDirection::Down,
                                         PadDirection::Up, PadDirection::Down};
    return defaults[action];
}

enum class BindingKind : int32_t { Empty, Key, Pad };

struct InputBinding {
    std::string Label(const DirectJoystickClass *pad) const;
    BindingKind kind = BindingKind::Empty;
    int32_t code = 0;

    static constexpr InputBinding Key(int key) {
        return key > 0 ? InputBinding{BindingKind::Key, key} : InputBinding{};
    }
    static constexpr InputBinding Pad(int pad) {
        return pad >= 0 && pad <= LastPadBinding ? InputBinding{BindingKind::Pad, pad} : InputBinding{};
    }
    bool Valid() const;
    bool Overlaps(InputBinding other) const;
    bool Pressed(const DirectJoystickClass *joystick) const;
};
using BindingPair = std::array<InputBinding, 2>;
using PlayerBindings = std::array<BindingPair, MAX_AKTIONEN>;
bool RemoveBinding(BindingPair &pair, InputBinding input);

struct ControlLayouts {
    PlayerBindings keyboard{};
    PlayerBindings controller{};
};

constexpr int NUM_COOL_LIGHTNINGS = 12;  // Number of flashes that make up the new cool flash

//----- Definitions of "actions"

enum class PlayerActionEnum {
  STEHEN,
  SCHIESSEN,
  SCHIESSEN_O,
  SCHIESSEN_RO,
  SCHIESSEN_LO,
//  SCHIESSEN_RU,
//  SCHIESSEN_LU,
  LAUFEN,
  SPRINGEN,
  DUCKEN,
  BLITZEN,      // All-round flash
  RADELN,       // Radels =
  RADELN_FALL,  // Falling as wheel
  SACKREITEN,   // Riding on the flight drone
  DREHEN,       // Turn around on the flight drone
  BEAMLADEN,    // Osama Beam (up)charge ;
  PISSEN,       // The player waited too long, and now poor Hurrican has to struggling badly
                // (Also known as "Charles Bronson" animation)
  SURFEN,       // Player surfs on enemies
  SURFENCROUCH, // Ducks while surfing
  SURFENJUMP,   // Jumping while surfing
  EXPLODIEREN,  // Hurrican Explodes
  TOT           // Hurrican is broken.
};

// Skill level
enum {
  SKILL_EASY = 0,
  SKILL_MEDIUM,
  SKILL_HARD,
  SKILL_HURRICAN
};

// --------------------------------------------------------------------------------------
// Class for the player
// --------------------------------------------------------------------------------------

class PlayerClass {
  private:
    uint32_t bl, br, bo, bu;  // block values in this frame so that we do not
    // must call the function, but only once per frame
    // Cache random offsets once per frame so both cameras see the same bolt.
    static constexpr int MaxBoltPoints = 30;
    VERTEX2D strahlen[NUM_COOL_LIGHTNINGS][MaxBoltPoints * 2];
    float lightningLength = 0.0f;
    glm::vec2 lightningOrigin{}, lightningDirection{};
    float AnimCount;                                           // When is the next animation?
    float BlitzStart;                                          // How long does it take to flash?
    float FlameTime;                                           // Seeing projectile flame?
    float AustrittX, AustrittY;                                // Austrite point of the projectile
    int AustrittAnim;
    int FlameAnim;      // Which projectile flame? (coincidence)
    int randomwert;     // Current rand value
    float changecount;  // Counter when the flashes change
    int lightningPoints = 0;
    bool nextWeaponHeld = false;
    bool previousWeaponHeld = false;
    void checkWeaponSwitch();
    int demoAimDirection = 0;
    friend void PlayDemo();
    int DiagonalAim() const;
    bool AimingUp() const { return Aktion[AKTION_OBEN] || DiagonalAim() != 0; }
    void UpdateAimPose();
    void UsePowerline();
    int blockedWheelSteer = 0;
    void MoveWheelHorizontally(float target);
    bool HasStandingClearance() const;
    uint32_t CheckSlope();
    void PrepareMovement();
    void PrepareFlight();

    float DamageCounter;        // How long in case of damage blinking?
    int PlayerNumber;    // DKS - Added this that indicates whether this
                         // player class is for player 1 (0) or 2 (1)
  public:
    bool GegnerDran;
    bool AlreadyDrawn;
    int SoundOff;
    std::bitset<MAX_AKTIONEN> Aktion;  // Array with buttons for actions
    ControlLayouts controls{};
    const PlayerBindings &BindingsFor(const DirectJoystickClass *pad) const { return pad ? controls.controller : controls.keyboard; }
    bool ActionPressed(int action, const DirectJoystickClass *joystick) const;
    std::string BindingName(InputBinding binding) const;

    bool CanBeDamaged;  // Can it hurt? (Not after LevelEnde etc.)

    bool GodMode;     // Invulnerable?
    bool WheelMode;   // Infinite Wheel?
    bool FlameThrower = false;
    bool FlyMode = false;
    bool NoClip = false;
    bool InfiniteLives = false;
    bool InfiniteTime = false;
    bool FullDiamonds = false;
    float TimeRemaining = 0.0f;
    bool IsInvulnerable() const;
    bool TimedOut() const {
        return TimeRemaining <= 0.0f && !InfiniteTime && !IsInvulnerable() && Handlung != PlayerActionEnum::TOT;
    }
    bool FreeFlight() const;
    void GiveShield();
    bool WasDamaged;  // Wounded that frame?

    RECT_struct CollideRect;           // Collision rectangle
    GegnerClass *AufPlattform;  // On a lift, etc.?
    bool InLiquid;              // Players in a liquid?
    bool JumpPossible;          // Can you jump?
    bool JumpedOnSurfboard;     // The surfboard initially goes off once animalically
    bool PowerLinePossible;     // Can you shoot a powerline?
    bool PunisherActive;        // Is the Punisher active?
    bool WalkLock;              // If you're standing, do you shoot diagonally?
    int AnimPhase;              // Current animation phase
    int AnimEnde;               // End of the animation
    float GameOverTimer;        // Timer for GameOver?
    float ShotDelay;            // Projectile deceleration
    float AutoFireCount;        // How many more autofires?
    float AutoFireExtra;        // How many seconds of Autofire Extra?
    float RiesenShotExtra;      // Players have just the Mega Giant Power shots?
    float xposold, yposold;     // Position of previous frame
    float xpos, ypos;           // Position of player
    float xspeed, yspeed;       // Current player speed
    float xadd, yadd;           // For the soft flying in "FlugSack-Riding" :P
    float BeamX, BeamY;         // Position of the weapon mouth for which particulates are loaded during beam loading
    float BeamCount;            // Counter for charge particles
    float AutoScrollspeed;      // At what speed do you scroll?
    float JumpySave;            // storing the coordinates, if
    float JumpxSave;            // The player where falls down
    float JumpStart;            // ypos of the starting point at the jump
    float JumpAdd;              // Then count it down again.
    float SmokeCount;           // Counter for smoking while flying FlugSack
    float BlitzWinkel;          // Current direction of the flash
    float BlitzCount;           // Lightning animation counter
    int BlitzAnim;              // Current Flash Animation
    PlayerActionEnum Handlung;  // What is the player doing?
    DirectionEnum Blickrichtung; // Where does the player go?
    float Energy;               // Energy
    float Armour;               // Armaments
    float Shield;               // Another shield?
    float BlinkCounter;         // The player lights up?
    int BlinkColor;             // In what color? 0 = none, 1 = red, 2 = green, 3 = blue, 4 = light blue
    D3DCOLOR CurrentColor;      // In what colour?
    long Score;                 // Points of the player
    int CollectedDiamonds;      // Number of gemstones collected
    int DiamondsThisLevel;      // Number of gemstones collected in this level
    int DiamondsFullGame;       // Number of gems collected throughout the game
    int LivesThisLevel;         // Number of OneUps collected in this level
    int LivesFullGame;          // Number of OneUps collected throughout the game
    int BlocksThisLevel;        // Number of power blocks found in this level
    int BlocksFullGame;         // Number of Powerblocks found throughout the game
    int Lives;                  // How many more lives?
    int SelectedWeapon;         // Selected weapon
    int CurrentWeaponLevel
        [4];               // Current level of weapons 1-4
                           //		int						CollectedPowerUps[4];	// Collected Powerups of Weapons 1-4
                           //		int						NextWeaponLevel[4];		// Next weapon level of weapons 1-4
    int BlitzLength;       // Length of flash
    int PowerLines;        // Number of Powerlines
    int Grenades;          // Number of shells
    int SmartBombs;        // Number of Smart Bombs
    int SecretThisLevel;   // Number of secrets in the level
    int SecretFullGame;    // Number of secrets in the entire game
    float BronsonCounter;  // Counter when the Hurrican starts to pull =
    int FesteAktion;       // What should the player do on his own?
    bool DoFesteAktion;
    Uint64 stageClearStarted = 0;
    bool StageClearRunning;
    const DirectJoystickClass *GetJoystick() const;
    bool UsingJoystick() const { return GetJoystick() != nullptr; }
    void PlayFeedback(int effect, float intensity = 1.0f) const;

    int JoystickIndex;       // Which joystick is used?
    int ControlType;
    float stickDeadzone = DefaultStickDeadzone;
    RumbleStrength rumbleStrength = RumbleStrength::Off;
    float ExplodingTimer;

    // DKS - Moved the player sprites into the class (they were static globals and
    //      therefore we had no control over the order of their construction/
    //      deconstruction)
    bool SpritesLoaded;  // DKS - Added this to indicate if all the
                         // textures below are loaded yet. Player 2's
                         // textures get loaded on-demand.
    DirectGraphicsSprite PlayerBlitz;
    DirectGraphicsSprite PlayerCrouch;
    DirectGraphicsSprite PlayerKucken;
    DirectGraphicsSprite PlayerIdle;
    DirectGraphicsSprite PlayerIdle2;
    DirectGraphicsSprite PlayerJump;
    DirectGraphicsSprite PlayerJumpUp;
    DirectGraphicsSprite PlayerJumpDiagonal;
    DirectGraphicsSprite PlayerRun;
    // DirectGraphicsSprite	PlayerRunDiagonal[FRAMES_RUN];  //DKS - This was commented out in original list of sprites
    DirectGraphicsSprite PlayerDiagonal;
    DirectGraphicsSprite PlayerOben;
    // DKS - This appears never to have been implemented (no image for it) so disabled it:
    // DirectGraphicsSprite	PlayerSurf;
    DirectGraphicsSprite PlayerPiss;  // Graphics for pissing when doing long nix =)
    DirectGraphicsSprite PlayerRide;  // Graphics for riding on the FlugSack
    DirectGraphicsSprite PlayerRad;   // Graphics for the wheel

    PlayerClass();             // Initiate Players
    ~PlayerClass() = default;  // Releasing Players
    // DKS - Added paramter to specify if the player being initialized is player 1 (0) or player 2 (1):
    void InitPlayer(int player_num);                           // Prepare for a new game
    void InitNewLevel();                                       // Preparing for a new level
    bool GetPlayerInput();                                     // Querying input equipment
    void PlayerShoot();                                        // Players shooting
    void PlayerGrenadeShoot();                                 // Sucking grenade
    void AnimatePlayer();                                      // Animate players
    void MovePlayer();                                         // Move players with current speed
    void SeparateCoopSpawn(const PlayerClass &partner);
    bool DrawPlayer(bool leuchten, bool farbe, bool advanceEffects = true);
    void FinishDrawingFrame();
    float LightningButtonContact(const GegnerClass &button) const;
    bool DoLightning(bool advanceEffects);                     // Lightning animate and draw
    void DrawLightning();
    void PrepareLightning(bool advanceEffects);
    bool LoadBeam(bool advanceEffects);                        // Charge the beam
    void DamagePlayer(float amount,                            // Player suffers damage
                      bool Override = false);
    void CenterLevel();  // Level centered on players

    // Player Move functions

    void runExplode();          // Players Just Explode
    void checkShoot();          // Does the player want to shoot?
    void handleAutoFire();      // Dealing with Autofire
    void DoStuffWhenDamaged();  // Sparks and smoke when the player has little energy
    void CarryPlatform(float distance, float targetY);
    void DoPlattformStuff();    // Moving on a platform
    void CheckForExplode();     // No more energy? Explode
    //void CalcWeaponLevels();
    void CalcFlamePos();        // Calculate position of flame
    glm::vec2 CalcAustrittsPunkt();  // Set muzzle coordinates and return the flash sprite offset.
    bool CheckLevelExit() const; // Players in the exit?
    void PlayerInExit();        // Players out of the level?
    bool OnDrone() const {
        return Handlung == PlayerActionEnum::SACKREITEN || Handlung == PlayerActionEnum::DREHEN;
    }
    void BoardDrone(float droneX, float droneY);
    bool Riding() const;        // All the players on a flight drone?
    void ScrollFlugsack();      // Scrolling in the flight drone level?

    // DKS - Player sprites are no longer static globals, but instead class member vars:
    //      This function will load the sprites specific to each player based on
    //      value of new member var PlayerNumber.
    void LoadSprites();
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

// DKS - PlayerClass array is now static, not dynamically-allocated:
// extern PlayerClass			*pPlayer[2];
extern PlayerClass Player[2];

extern int Stage;     // Current level
extern int NewStage;  // New level
extern int Skill;     // 0 = easy, 1 = medium, 2 = hard, 3 = Hurrican

#endif
