// File : Player.cpp

// --------------------------------------------------------------------------------------
//
// Functions for the player
// Edit key input and animate players accordingly, etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "Player.hpp"
#include <stdio.h>
#include <algorithm>
#include <string>
#include "Console.hpp"
#include "DX8Font.hpp"
#include "DX8Graphics.hpp"
#include "DX8Input.hpp"
#include "DX8Sound.hpp"
#include "GUISystem.hpp"
#include "GetKeyName.hpp"
#include "Gameplay.hpp"
#include "Gegner_Helper.hpp"
#include "Globals.hpp"
#include "Logdatei.hpp"
#include "Main.hpp"
#include "Menu.hpp"
#include "Outtro.hpp"
#include "Partikelsystem.hpp"
#include "Projectiles.hpp"
#include "Tileengine.hpp"
#include "Timer.hpp"

extern bool DEMORecording;

int Stage;     // Current level
int NewStage;  // New level
int Skill;     // 0 = easy, 1 = medium, 2 = hard, 3 = Hurrican

constexpr int TUTORIAL_END = 99;
constexpr int StandingTop = 12;
constexpr int CrouchingTop = 32;
constexpr int RollingTop = 40;

// --------------------------------------------------------------------------------------
// Player class
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Constructor: initialize players and load graphics
// --------------------------------------------------------------------------------------

PlayerClass::PlayerClass() {
    // DKS - New variable PlayerNumber represents which player a class instance
    //      represents. PlayerNumber will be set to 1 if InitPlayer(1) is called,
    //      or will remain 0 as it is here when InitPlayer(0) is called.
    PlayerNumber = 0;  // This will be set to 1 if InitPlayer(1) is called on a class instance.
    SoundOff = 0;      // This will be set to 1 if InitPlayer(1) is called on a class instance.

    // DKS - Added initialization of member vars here, since Main.cpp was just doing a memset to
    //      fill the entire class with 0's and that won't do now that we have the sprites as
    //      member vars.
    AnimCount = 0.0f;
    BlitzStart = 0.0f;
    FlameTime = 0.0f;
    AustrittX = AustrittY = 0.0f;
    AustrittAnim = 0;
    FlameAnim = 0;
    randomwert = 0;
    changecount = 0;
    GegnerDran = false;
    AlreadyDrawn = false;
    Aktion.reset();
    CanBeDamaged = false;
    GodMode = false;
    WheelMode = false;
    WasDamaged = false;
    memset(&CollideRect, 0, sizeof(CollideRect));
    AufPlattform = nullptr;
    InLiquid = false;
    JumpPossible = false;
    JumpedOnSurfboard = false;
    PowerLinePossible = false;
    PunisherActive = false;
    WalkLock = false;
    AnimPhase = 0;
    AnimEnde = 0;
    GameOverTimer = 0;
    ShotDelay = 0;
    AutoFireCount = 0;
    AutoFireExtra = 0;
    RiesenShotExtra = 0;
    xposold = yposold = 0;
    xpos = ypos = 0;
    xspeed = yspeed = 0;
    xadd = yadd = 0;
    BeamX = BeamY = 0;
    BeamCount = 0;
    AutoScrollspeed = 0;
    JumpySave = 0;
    JumpxSave = 0;
    JumpStart = 0;
    JumpAdd = 0;
    SmokeCount = 0;
    BlitzWinkel = 0.0f;
    BlitzCount = 0;
    BlitzAnim = 0;
    Handlung = PlayerActionEnum::STEHEN;
    Blickrichtung = DirectionEnum::RECHTS;
    Energy = 0.0f;
    Armour = 0.0f;
    Shield = 0.0f;
    DamageCounter = 0.0f;
    BlinkCounter = 0.0f;
    BlinkColor = 0;
    CurrentColor = 0;
    Score = 0;
    CollectedDiamonds = 0;
    DiamondsThisLevel = 0;
    DiamondsFullGame = 0;
    LivesThisLevel = 0;
    LivesFullGame = 0;
    BlocksThisLevel = 0;
    BlocksFullGame = 0;
    Lives = 0;
    SelectedWeapon = 0;
    memset(CurrentWeaponLevel, 0, sizeof(CurrentWeaponLevel));
    BlitzLength = 0;
    PowerLines = 0;
    Grenades = 0;
    SmartBombs = 0;
    SecretThisLevel = 0;
    SecretFullGame = 0;
    BronsonCounter = 0;
    FesteAktion = 0;
    DoFesteAktion = false;
    StageClearRunning = false;
    JoystickIndex = 0;
    ControlType = 0;
    ExplodingTimer = 0;

    SpritesLoaded = false;  // DKS - Added this bool so sprites can be loaded on-demand

    // DKS - All the rest of the following were already present in the constructor, but
    //      likely having no effect at all because the game was memsetting each player
    //      class to 0 after allocating each player with new(). I hope there are no
    //      unintended consequences of leaving these at the bottom of the constructor,
    //      where they will now have an effect.
    Stage = -1;  // There's no game going on yet
    NewStage = -1;
    StageClearRunning = false;
    ControlType = CONTROLTYPE_KEYBOARD;
    JoystickIndex = 0;
    GodMode = false;
    WheelMode = false;
    ExplodingTimer = 0.0f;
    BeamCount = 0.0f;
    changecount = 0.0f;
    memset(&strahlen, 0, sizeof(strahlen));
}

// --------------------------------------------------------------------------------------
// Prepare players for a new game
// --------------------------------------------------------------------------------------

// DKS - InitPlayer now takes an argument the class uses to set which player number
//      a specific class instance is. 0 for Player1, 1 for Player2.
void PlayerClass::InitPlayer(int player_num) {
    if (player_num == 1) {
        PlayerNumber = 1;
        SoundOff = 1;
    } else {
        PlayerNumber = 0;
        SoundOff = 0;
    }

    // DKS - Load each player's individual set of sprites (Player 1's has red highlights,
    //      Player 2 has blue highlights).
    LoadSprites();

    BronsonCounter = 0.0f;
    Score = 0;
    Stage = 1;
    NewStage = 1;
    Lives = 3;
    Armour = MAX_ARMOUR;
    Energy = MAX_ENERGY;
    yspeed = 0.0f;
    yadd = 0.0f;

    // Initializing weapons
    PowerLines = 3;
    Grenades = 3;
    SmartBombs = 1;
    SelectedWeapon = 0;

    CollectedDiamonds = 0;

    /*
        for(int i=0; i<4; i++)
            CollectedPowerUps[i] = 0;
    */

   std::fill(std::begin(CurrentWeaponLevel), std::end(CurrentWeaponLevel), 0);

    CurrentWeaponLevel[0] = 1;

    // Flash
    BlitzLength = 3;            // Current
    CurrentWeaponLevel[3] = 2;  // Longitude
    // NextWeaponLevel	  [3] = 3;			// How many PowerUps to the next level?

    AutoFireCount = 0.0f;
    AutoFireExtra = 0.0f;
    RiesenShotExtra = 0.0f;

    // Does the player play the tutorial level? then set all extra weapons to zero
    //
    if (RunningTutorial) {
        PowerLines = 0;
        Grenades = 0;
        SmartBombs = 0;
    }

    GodMode = false;
    WheelMode = false;
    FlameThrower = false;
    FlyMode = false;
    NoClip = false;
    InfiniteLives = false;
    InfiniteTime = false;
    FullDiamonds = false;
    InitNewLevel();
    AutoScrollspeed = 0.0f;
}

// --------------------------------------------------------------------------------------
// Prepare players for a new level
// --------------------------------------------------------------------------------------

void PlayerClass::InitNewLevel() {
    if (Handlung == PlayerActionEnum::TOT)
        return;

    BronsonCounter = 0.0f;
    Handlung = PlayerActionEnum::STEHEN;
    JumpAdd = 0.0f;
    AnimPhase = 0;
    AnimCount = 0.0f;
    xspeed = 0.0f;
    yspeed = 0.0f;
    xadd = 0.0f;
    yadd = 0.0f;
    Blickrichtung = DirectionEnum::RECHTS;
    JumpPossible = true;
    CollideRect.left = 20;
    CollideRect.top = 12;
    CollideRect.right = 50;
    CollideRect.bottom = 80;
    Energy = MAX_ENERGY;
    Armour = MAX_ARMOUR;

    // Initializing weapons
    ShotDelay = 0.0f;
    BlitzWinkel = 0.0f;
    BlitzCount = 0.0f;
    BlitzAnim = 0;
    PowerLinePossible = true;

    AufPlattform = nullptr;
    InLiquid = false;
    JumpedOnSurfboard = false;

    DamageCounter = 0.0f;
    Shield = 0.0f;

    GameOverTimer = 0.0f;

    FlameTime = 0.0f;

    SecretThisLevel = 0;
    DiamondsThisLevel = 0;
    LivesThisLevel = 0;
    BlocksThisLevel = 0;

    CanBeDamaged = true;
    WalkLock = true;

    FesteAktion = -1;
    DoFesteAktion = false;
    StageClearRunning = false;

    // At the beginning of the level, all lists with enemies, shots and particles are deleted.
    PartikelSystem.ClearAll();
    Gegner.ClearAll();
    Projectiles.ClearAll();
}

// --------------------------------------------------------------------------------------
// Players Just Explode
// --------------------------------------------------------------------------------------

void PlayerClass::runExplode() {
    ExplodingTimer -= Timer.sync(1.0f);

    // Has the explosion finished?
    //
    if (ExplodingTimer <= 0.0f) {
        // Restoring rectangles
        //
        CollideRect.left = 20;
        CollideRect.top = 12;
        CollideRect.right = 50;
        CollideRect.bottom = 79;

        // Then take off a life
        if (!InfiniteLives)
            Lives--;
        if (Lives < 0)
            Handlung = PlayerActionEnum::TOT;

        // Reduce the current weapon by one step
        //
        if (CurrentWeaponLevel[SelectedWeapon] > 1)
            CurrentWeaponLevel[SelectedWeapon]--;

        // Lightning by a step shortened
        //
        if (CurrentWeaponLevel[3] > 2)
            CurrentWeaponLevel[3]--;

        // Powerlines again bet minimally on number of players
        if (PowerLines < NUMPLAYERS)
            PowerLines = NUMPLAYERS;

        // grenades again bet minimally on number of players
        if (Grenades < NUMPLAYERS)
            Grenades = NUMPLAYERS;

        // DKS - This was commented out in original source
        // SmartBombs set minimum to 1 again
        // if (SmartBombs < 1)
        //	SmartBombs = 1;

        if (Lives >= 0 && TileEngine.Zustand == TileStateEnum::SCROLLBAR &&
                Handlung != PlayerActionEnum::SACKREITEN &&
                Handlung != PlayerActionEnum::DREHEN) {
            xpos = JumpxSave;  // Re-establish the old position if
            ypos = JumpySave;  // The player eg fell down an abyss
            xposold = JumpxSave;
            yposold = JumpySave;
        }

        // Does the player have Game Over?
        if (Player[0].Lives < 0 && (NUMPLAYERS == 1 || Player[1].Lives < 0)) {
            Player[0].Lives = -1;
            Player[1].Lives = -1;
            Player[0].GameOverTimer = 50.0f;

            // DKS - We should really just stop all songs (it was missing MUSIC::PUNISHER from this list anyway)
            // SoundManager.StopSong(MUSIC::STAGEMUSIC, false);
            // SoundManager.StopSong(MUSIC::FLUGSACK, false);
            // SoundManager.StopSong(MUSIC::BOSS, false);
            SoundManager.StopSongs();  // DKS - Added this to replace above 3 lines

            SoundManager.StopSounds();
            SoundManager.PlaySong(MUSIC::GAMEOVER, false);
            pMenu->AktuellerZustand = 0;
        }

        // Or is it being spat again?
        else if (Lives >= 0) {
            Shield += 20.0f;

            // Energy and wheel energy back to full
            Energy = MAX_ENERGY;
            Armour = MAX_ARMOUR;

            // In the elevator level? Then start again on the elevator
            //
            if (g_Fahrstuhl_yPos > -1.0f) {
                xpos = TileEngine.XOffset + 320.0f - 35;
                ypos = g_Fahrstuhl_yPos - CollideRect.bottom - 1;
                xposold = JumpxSave = xpos;
                yposold = JumpySave = ypos;
            }
            if (NUMPLAYERS == 2) {
                const float spawnX = xpos;
                SeparateCoopSpawn(Player[1 - PlayerNumber]);
                if (spawnX != xpos)
                    xposold = JumpxSave = xpos;
            }
            Projectiles.PushProjectile(xpos, ypos, SHIELDSPAWNER, this);
            Projectiles.PushProjectile(xpos, ypos, SHIELDSPAWNER2, this);
        }

        if (Lives < -1)
            Lives = -1;

        if (Handlung != PlayerActionEnum::SACKREITEN &&
                Handlung != PlayerActionEnum::DREHEN &&
                Handlung != PlayerActionEnum::TOT)
            Handlung = PlayerActionEnum::SPRINGEN;

        yspeed = 0.0f;
        JumpAdd = 0.0f;
    }
}

// --------------------------------------------------------------------------------------
// Does the player want to shoot?
// --------------------------------------------------------------------------------------

void PlayerClass::checkShoot() {
    // DKS - No need to check if sound is playing, just ask to stop it:
    // if (!Aktion[AKTION_SHOOT] &&
    //        FlameThrower == true &&
    //        SoundManager.its_Sounds[SOUND::FLAMETHROWER + SoundOff]->isPlaying)
    //    SoundManager.StopWave(SOUND::FLAMETHROWER + SoundOff);
    if (!Aktion[AKTION_SHOOT] && FlameThrower)
        SoundManager.StopWave(SOUND::FLAMETHROWER + SoundOff);

    // Ordinary projectile with primary weapon?
    //
    if (Aktion[AKTION_SHOOT] && Handlung != PlayerActionEnum::BLITZEN &&
            Handlung != PlayerActionEnum::BEAMLADEN &&
            Handlung != PlayerActionEnum::DREHEN &&
            AutoFireCount > 0.0f && ShotDelay <= 0.0f) {
        ShotDelay = PLAYER_SHOTDELAY;
        PlayerShoot();

        if (Handlung != PlayerActionEnum::LAUFEN &&
                Handlung != PlayerActionEnum::SPRINGEN &&
                Handlung != PlayerActionEnum::SACKREITEN &&
                Handlung != PlayerActionEnum::RADELN &&
                Handlung != PlayerActionEnum::RADELN_FALL && WalkLock)
            AnimPhase = 1;

        // Todo always continuous fire?
        /*// Only in "Easy" continuous fire
        // Reduce Autofire Count
        //
        if (Skill > SKILL_EASY)
            AutoFireCount -= 1.0f;*/

        if (AutoFireExtra > 0.0f)
            ShotDelay /= 2.25f;

        // When riding sack, still move the player through the setback
        //
        if (Handlung == PlayerActionEnum::SACKREITEN) {
            if (Blickrichtung == DirectionEnum::LINKS)
                xadd += 2.0f;
            else
                xadd -= 2.0f;
        }
    }

    // Shooting grenades?
    //
    if (Aktion[AKTION_GRANATE] && PowerLinePossible && Grenades > 0 &&
            Handlung != PlayerActionEnum::RADELN &&
            Handlung != PlayerActionEnum::RADELN_FALL &&
            Handlung != PlayerActionEnum::BLITZEN &&
            Handlung != PlayerActionEnum::DREHEN &&
            Handlung != PlayerActionEnum::BEAMLADEN) {
        PlayerGrenadeShoot();
    }

    // Can you shoot again?
    //
    if (!Aktion[AKTION_SHOOT]) {
        ShotDelay = 0.0f;

        if (AutoFireCount < 3.0f)
            AutoFireCount = 3.0f;
    }

    if (ShotDelay > 0.0f)
        ShotDelay -= Timer.sync(1.0f);
    else
        ShotDelay = 0.0f;
}

// --------------------------------------------------------------------------------------
// Dealing with Autofire
// --------------------------------------------------------------------------------------

void PlayerClass::handleAutoFire() {
    // Counting down Autofire collected
    //
    if (AutoFireExtra > 0.0f) {
        AutoFireExtra -= Timer.sync(0.5f);
        AutoFireCount = 3;
    } else {
        AutoFireExtra = 0.0f;
    }

    // Counting down the collected GiantShotExtra
    //
    if (RiesenShotExtra > 0.0f)
        RiesenShotExtra -= Timer.sync(0.5f);
    else
        RiesenShotExtra = 0.0f;
}

// --------------------------------------------------------------------------------------
// Query input devices and let players respond accordingly
// --------------------------------------------------------------------------------------

const DirectJoystickClass *PlayerClass::GetJoystick() const {
    if (ControlType == CONTROLTYPE_JOY || ControlType == CONTROLTYPE_AUTO)
        return DirectInput.GetJoystick(JoystickIndex);
    return nullptr;
}

bool InputBinding::Valid() const {
    switch (kind) {
        case BindingKind::Empty: return code == 0;
        case BindingKind::Pad: return code >= 0 && code <= LastPadBinding;
        case BindingKind::Key:
            return code > 0 && SDL_GetScancodeFromKey(code, nullptr) != SDL_SCANCODE_UNKNOWN;
    }
    return false;
}

bool InputBinding::Overlaps(InputBinding other) const {
    if (kind == BindingKind::Empty || other.kind != kind)
        return false;
    if (code == other.code)
        return true;
    if (kind != BindingKind::Pad)
        return false;
    // Old profiles can store a mapped D-pad as a button. Auto directions read
    // that same D-pad and the left stick, so these assignments also overlap.
    const auto concrete = [](int value) {
        if (value >= ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_UP) && value <= ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) {
            constexpr PadDirection dirs[] = {PadDirection::Up, PadDirection::Down, PadDirection::Left, PadDirection::Right};
            return PadDirectionBinding(PadDirectionSource::DPad, dirs[value - ControllerButton(SDL_GAMEPAD_BUTTON_DPAD_UP)]);
        }
        return value;
    };
    int a = concrete(code), b = concrete(other.code);
    if (a == b)
        return true;
    if (a > b)
        std::swap(a, b);
    if (a < MAX_JOYSTICKBUTTONS || a >= PadDirectionBinding(PadDirectionSource::RightStick, PadDirection::Left))
        return false;
    const auto direction = static_cast<PadDirection>((a - MAX_JOYSTICKBUTTONS) % static_cast<int>(PadDirection::Count));
    return b == AutomaticPadBinding(direction);
}

bool RemoveBinding(BindingPair &pair, InputBinding input) {
    const bool first = input.Overlaps(pair[0]);
    const bool second = input.Overlaps(pair[1]);
    if (second)
        pair[1] = {};
    if (first)
        pair = {pair[1], InputBinding{}};
    return first || second;
}

bool InputBinding::Pressed(const DirectJoystickClass *joystick) const {
    if (kind == BindingKind::Key)
        return KeyDown(code);
    if (kind != BindingKind::Pad || !joystick)
        return false;
    return IsPadDirectionBinding(code) ? joystick->DirectionPressed(code) : joystick->ButtonPressed(code);
}

bool PlayerClass::ActionPressed(int action, const DirectJoystickClass *joystick) const {
    if ((action == ACTION_LOOK_LEFT || action == ACTION_LOOK_RIGHT) && !TileEngine.CanLookSideways())
        return false;
    for (const auto binding : BindingsFor(joystick)[action]) {
        if (binding.Pressed(joystick))
            return true;
    }
    return false;
}

std::string InputBinding::Label(const DirectJoystickClass *pad) const {
    if (kind == BindingKind::Key) return std::string("[") + MenuText(GetKeyName(code)) + "]";
    if (kind != BindingKind::Pad) return TextArray[TEXT::NICHT_DEFINIERT];
    const char *name = IsPadDirectionBinding(code) ? DirectJoystickClass::DirectionName(code) :
                       pad ? pad->BindingName(code) : nullptr;
    return "(" + (name ? std::string(MenuText(name)) : std::string(TextArray[TEXT::BUTTON]) + " " +
                 std::to_string(code + 1)) + ")";
}

std::string PlayerClass::BindingName(InputBinding binding) const { return binding.Label(GetJoystick()); }

void PlayerClass::PlayFeedback(int effect, float intensity) const {
    if (const auto *joystick = GetJoystick())
        joystick->ForceFeedbackEffect(effect, rumbleStrength, intensity);
}

int PlayerClass::DiagonalAim() const {
    if (DEMOPlaying)
        return demoAimDirection;
    return Aktion[AKTION_OBEN] ? int(Aktion[AKTION_RECHTS]) - int(Aktion[AKTION_LINKS]) : 0;
}

void PlayerClass::UpdateAimPose() {
    const bool aimingPose = Handlung == PlayerActionEnum::SCHIESSEN_O || Handlung == PlayerActionEnum::SCHIESSEN_LO ||
                            Handlung == PlayerActionEnum::SCHIESSEN_RO;
    if (Handlung != PlayerActionEnum::STEHEN && Handlung != PlayerActionEnum::LAUFEN &&
        Handlung != PlayerActionEnum::SPRINGEN && !aimingPose)
        return;
    const int direction = DiagonalAim();
    if (direction)
        Blickrichtung = direction < 0 ? DirectionEnum::LINKS : DirectionEnum::RECHTS;
    if (Handlung == PlayerActionEnum::SPRINGEN)
        return;
    if (direction)
        Handlung = direction < 0 ? PlayerActionEnum::SCHIESSEN_LO : PlayerActionEnum::SCHIESSEN_RO;
    else if (Aktion[AKTION_OBEN])
        Handlung = PlayerActionEnum::SCHIESSEN_O;
    else if (aimingPose)
        Handlung = PlayerActionEnum::STEHEN;
}

bool PlayerClass::GetPlayerInput() {
    // tot?
    if (Handlung == PlayerActionEnum::TOT)
        return false;

    // Is the player still exploding?
    //
    if (Handlung == PlayerActionEnum::EXPLODIEREN) {
        runExplode();
        return false;
    }

    // First put all actions on false
    //
    Aktion.reset();

    // and set movement speed to 0 for the next frame, unless you run on ice
    if (TileEngine.BlockUntenNormal(xpos, ypos, xposold, yposold, CollideRect) & BLOCKWERT_EIS) {
        xspeed *= PLAYER_ICESSLOWDOWN;
    } else {
        xspeed = 0.0f;
    }

    // Request actions by keyboard input if the
    // Players can move straight =
    //
    //	if (TileEngine.Zustand != ZUSTAND_SCROLLTOPLAYER)
    {
        // Is the demo on?
        if (DEMOPlaying)
            PlayDemo();

        // Or a firm action?
        else if (DoFesteAktion) {
            if (FesteAktion >= 0 && FesteAktion < MAX_AKTIONEN)
                Aktion[FesteAktion] = true;
        }
        // Or is the player playing?
        else {
            const auto *joystick = GetJoystick();
            for (int action = 0; action < MAX_AKTIONEN; ++action)
                Aktion[action] = !IsRetiredWeaponSlot(action) && ActionPressed(action, joystick);

            // Recording movements?
            if (DEMORecording)
                RecordDemo();
        }
    }

    UpdateAimPose();

    // Shooting the players?
    //
    checkShoot();

    // Autofire and giant shot extra
    //
    handleAutoFire();

    // Changing weapons?
    checkWeaponSwitch();

    if (Aktion.any()) {
        BronsonCounter = 0.0f;
        if (Handlung == PlayerActionEnum::PISSEN)
            Handlung = PlayerActionEnum::STEHEN;
    }

    // Increase Bronson Counter
    if ((Handlung == PlayerActionEnum::STEHEN || Handlung == PlayerActionEnum::PISSEN) &&
            !RunningTutorial) {
        BronsonCounter += Timer.sync(1.0f);
    } else {
        BronsonCounter = 0.0f;

        if (Handlung == PlayerActionEnum::PISSEN)
            Handlung = PlayerActionEnum::STEHEN;
    }

    // and maybe also get started with Bronson =
    //
    if (BronsonCounter > 200.0f) {
        if (Handlung != PlayerActionEnum::PISSEN) {
            AnimCount = 0.0f;
            AnimPhase = 0;
            Handlung = PlayerActionEnum::PISSEN;
        }
    }

    return true;
}

// --------------------------------------------------------------------------------------
// Sparks and smoke when the player is battered
// --------------------------------------------------------------------------------------

void PlayerClass::DoStuffWhenDamaged() {
    if (Console.Showing || Handlung == PlayerActionEnum::EXPLODIEREN)
        return;

    static float sparkcount = 0.0f;
    static float smokecount = 0.0f;

    // Still a lot of energy? Then get out right away.
    //
    if (Energy > MAX_ENERGY / 2.0f)
        return;

    // Counting down spark counters
    //
    if (sparkcount > 0.0f)
        sparkcount -= Timer.sync(1.0f);
    else {
        sparkcount = static_cast<float>(GetRandom(static_cast<int>(Energy / 2.0f + 2.0f))) + 5;

        // Include a spark of "damage effect" by chance
        //
        int effect = GetRandom(3);

        switch (effect) {
            // Normal sparks
            //
            case 0: {
                float x = xpos + static_cast<float>(20 + GetRandom(40));
                float y = ypos + static_cast<float>(20 + GetRandom(40));

                for (int i = 0; i < 5; i++)
                    PartikelSystem.PushPartikel(x + GetRandom(4), y + GetRandom(4), FUNKE);

                PartikelSystem.PushPartikel(x - 20.0f, y - 20.0f, LASERFLAME);
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::FUNKE);
            } break;

            // Long sparks
            //
            case 1: {
                float x = xpos + static_cast<float>(20 + GetRandom(40));
                float y = ypos + static_cast<float>(20 + GetRandom(40));

                for (int i = 0; i < 5; i++)
                    PartikelSystem.PushPartikel(x + GetRandom(4), y + GetRandom(4), LONGFUNKE);

                PartikelSystem.PushPartikel(x - 20, y - 20, LASERFLAME);
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::FUNKE);
            } break;
        }
    }

    // Counting down smoke meters
    //
    if (smokecount > 0.0f)
        smokecount -= Timer.sync(1.0f);
    else {
        smokecount = 0.8f;

        // Smoke by chance
        //
        if (Energy < MAX_ENERGY / 3.0f + 5.0f)
            if (GetRandom(2) == 0)
                PartikelSystem.PushPartikel(xpos + 10.0f + GetRandom(30), ypos + 20.0f + GetRandom(40), SMOKE2);

        // Smoke column
        //
        if (Energy < MAX_ENERGY / 4.0f + 5.0f)
            PartikelSystem.PushPartikel(xpos + 26.0f + Direction::asInt(Blickrichtung) * 4 + GetRandom(4),
                                        ypos + 20.0f + GetRandom(4), SMOKE3);
    }
}

// --------------------------------------------------------------------------------------
// Test energy if <= 0. Then explode
// --------------------------------------------------------------------------------------

void PlayerClass::CheckForExplode() {
    if (Energy <= 0.0f &&
            Handlung != PlayerActionEnum::EXPLODIEREN &&
            GameOverTimer == 0.0f) {
        // DKS - No need to check if the sounds are playing, just request they stop:
        // if (SoundManager.its_Sounds[SOUND::ABZUG + SoundOff]->isPlaying == true)
        //    SoundManager.StopWave(SOUND::ABZUG + SoundOff);

        // if (SoundManager.its_Sounds[SOUND::BLITZ + SoundOff]->isPlaying == true)
        //    SoundManager.StopWave(SOUND::BLITZ + SoundOff);

        // if (SoundManager.its_Sounds[SOUND::BEAMLOAD + SoundOff]->isPlaying == true)
        //    SoundManager.StopWave(SOUND::BEAMLOAD + SoundOff);
        SoundManager.StopWave(SOUND::ABZUG + SoundOff);
        SoundManager.StopWave(SOUND::BLITZ + SoundOff);
        SoundManager.StopWave(SOUND::BEAMLOAD + SoundOff);

        if (const auto *joystick = GetJoystick())
            joystick->StopForceFeedbackEffect(FFE_BLITZ);

        // Straightening the screen at any jerks
        glm::mat4x4 matRot = glm::mat4x4(1.0f); // Rotation matrix
        g_matModelView = matRot * g_matView;
#if defined(USE_GL1)
        load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif

        CollideRect.left = 0;
        CollideRect.right = 0;
        CollideRect.top = 0;
        CollideRect.bottom = 0;

        // Explode players and harm enemies
        //
        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
        Gegner.DamageEnemiesonScreen(xpos + 35, ypos + 40, 400);

        // Disappearance of Piss message
        BronsonCounter = 0.0f;

        Shield = 0.0f;

        ShakeScreen(5, xpos + 35.0f, ypos + 40.0f);

        for (int i = 0; i < 3; i++)
            PartikelSystem.PushPartikel(xpos + 10 + GetRandom(50), ypos + 10 + GetRandom(50), SPLITTER);

        for (int i = 0; i < 10; i++)
            PartikelSystem.PushPartikel(xpos + 10 + GetRandom(50), ypos + 10 + GetRandom(50), SPIDERSPLITTER);

        PartikelSystem.PushPartikel(xpos + 35 - 90, ypos + 40 - 90, EXPLOSION_GIGA);
        PartikelSystem.PushPartikel(xpos + 35, ypos + 40, SHOCKEXPLOSION);
        PartikelSystem.PushPartikel(xpos - 20, ypos - 20, EXPLOSIONFLARE);

        // DKS - Player 2 sprite is blue, so I added separate particles and particle art for them
        //      that are colored blue, and PlayerClass now tracks which player it is assigned to.
        if (PlayerNumber == 0) {
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_KOPF);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_ARM1);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_ARM2);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_BEIN1);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_BEIN2);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_WAFFE);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_TORSO);
        } else {
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_KOPF);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_ARM1);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_ARM2);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_BEIN1);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_BEIN2);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_WAFFE);
            PartikelSystem.PushPartikel(xpos + 20, ypos + 10, HURRITEILE_P2_TORSO);
        }

        PartikelSystem.PushPartikel(xpos - 88, ypos - 88, GRENADEFLARE);

        ExplodingTimer = 30.0f;

        // Punishers disappear
        for (auto& enemy: Gegner.enemies) {
            if (enemy->GegnerArt == PUNISHER) {
                GegnerPunisher *pPunisher = reinterpret_cast<GegnerPunisher *>(enemy.get());
                pPunisher->Vanish();
            }
        }

        if (Handlung == PlayerActionEnum::SACKREITEN || Handlung == PlayerActionEnum::DREHEN) {
            // Coming back up from below?
            if (ypos >= TileEngine.YOffset + 475.0f) {
                ypos = TileEngine.YOffset + 470.0f;
                yadd = -25.0f;
            }

            ExplodingTimer = 0.0f;
            SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);

            for (int i = 0; i < 15; i++)
                PartikelSystem.PushPartikel(xpos - 10 + GetRandom(80), ypos - 10 + GetRandom(80), EXPLOSION_MEDIUM2);

            for (int i = 0; i < 40; i++)
                PartikelSystem.PushPartikel(xpos + GetRandom(90), ypos + GetRandom(90), LONGFUNKE);
            runExplode();
        } else if (Handlung != PlayerActionEnum::TOT) {
            Handlung = PlayerActionEnum::EXPLODIEREN;
        }

        PlayFeedback(FFE_BIGRUMBLE);
        InLiquid = false;
    }
}

// --------------------------------------------------------------------------------------
// Animate players
// --------------------------------------------------------------------------------------

bool PlayerClass::HasStandingClearance() const {
    RECT_struct standing = CollideRect;
    standing.top = StandingTop;
    return !TileEngine.OverlapsSolidWall(xpos, ypos, standing);
}

void PlayerClass::MoveWheelHorizontally(float target) {
    const float start = xpos;
    if (yspeed >= 0.0f && (bu & (BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R))) {
        float floor = ypos;
        if (TileEngine.BlockSlopes(target, floor, CollideRect, 0.0f) &&
            std::abs(floor - ypos) <= std::abs(target - start) + 2.0f) {
            // Follow a continuous ramp. Sweep uphill before advancing and downhill after it.
            const float high = std::min(ypos, floor);
            if (TileEngine.ClipWallMotion(ypos, high, start, CollideRect, false) == high &&
                TileEngine.ClipWallMotion(start, target, high, CollideRect, true) == target &&
                TileEngine.ClipWallMotion(high, floor, target, CollideRect, false) == floor &&
                !TileEngine.OverlapsSolidWall(target, floor, CollideRect)) {
                xpos = target;
                ypos = floor;
                return;
            }
        }
    }
    xpos = TileEngine.ClipWallMotion(start, target, ypos, CollideRect, true);
    if (xpos != target) {
        // A vertical face can meet a slope. Rebound even while the wheel is still on the ramp.
        const bool pushingWall = Blickrichtung == DirectionEnum::LINKS ? Aktion[AKTION_LINKS] : Aktion[AKTION_RECHTS];
        blockedWheelSteer = pushingWall ? Direction::asInt(Blickrichtung) : 0;
        Blickrichtung = Direction::invert(Blickrichtung);
        xspeed = -xspeed;
    }
}

uint32_t PlayerClass::CheckSlope() {
    float slopeY = ypos;
    const auto block = TileEngine.BlockSlopes(xpos, slopeY, CollideRect, yspeed);
    if (block && !TileEngine.OverlapsSolidWall(xpos, slopeY, CollideRect)) {
        ypos = slopeY;
        return block;
    }
    return 0;
}

bool PlayerClass::IsInvulnerable() const {
    // Toggling god during a lesson must never turn off tutorial protection.
    return RunningTutorial || GodMode;
}

bool PlayerClass::FreeFlight() const {
    // Leave scripted exits, mounts and the end of a charged shot to their own handlers.
    if ((!FlyMode && !NoClip) || DoFesteAktion || StageClearRunning ||
        Handlung == PlayerActionEnum::SACKREITEN || Handlung == PlayerActionEnum::DREHEN ||
        Handlung == PlayerActionEnum::BEAMLADEN || Handlung == PlayerActionEnum::BLITZEN)
        return false;
    return NoClip || CollideRect.top == StandingTop || HasStandingClearance();
}

void PlayerClass::PrepareFlight() {
    xposold = xpos;
    yposold = ypos;
    bl = br = bo = bu = 0;
    CollideRect.top = StandingTop;
    JumpAdd = PLAYER_JUMPADDSPEED;
    yspeed = 0.0f;

    const int dx = int(Aktion[AKTION_RECHTS]) - int(Aktion[AKTION_LINKS]);
    const int dy = int(Aktion[AKTION_DUCKEN] || Aktion[AKTION_UNTEN]) -
                   int(Aktion[AKTION_OBEN] || Aktion[AKTION_JUMP]);
    if (NoClip || dy < 0)
        AufPlattform = nullptr;

    const float speed = dx && dy ? PLAYER_MOVESPEED / std::sqrt(2.0f) : PLAYER_MOVESPEED;
    if (dx)
        Blickrichtung = dx < 0 ? DirectionEnum::LINKS : DirectionEnum::RECHTS;

    const float target = std::clamp(ypos + Timer.sync(dy * speed), 0.0f,
                                    float(TileEngine.LEVELPIXELSIZE_Y - PLAYER_FRAME_HEIGHT));
    if (!AufPlattform)
        ypos = NoClip ? target : TileEngine.ClipVerticalMotion(ypos, target, xpos, CollideRect);

    // Use the same floor sweep as landing, including the one-pixel gap on slopes.
    if (!NoClip && dy >= 0 && !AufPlattform) {
        const float floor = TileEngine.ClipVerticalMotion(ypos, ypos + 1.1f, xpos, CollideRect);
        if (floor <= ypos + 1.0f) {
            ypos = floor;
            bu = TileEngine.GroundContact(xpos, ypos, CollideRect);
            if (!bu)
                bu = CheckSlope();
        }
    }
    const bool grounded = AufPlattform || bu;
    JumpPossible = grounded;
    xspeed = dx * (grounded ? PLAYER_MOVESPEED : speed);
    const auto pose = !grounded ? PlayerActionEnum::SPRINGEN :
                      dx ? PlayerActionEnum::LAUFEN : PlayerActionEnum::STEHEN;
    if (Handlung != pose) {
        Handlung = pose;
        AnimPhase = grounded ? 0 : 2;
        AnimCount = 0.0f;
    }
}

void PlayerClass::BoardDrone(float droneX, float droneY) {
    // Centre the combined sprite on the drone even if the player caught its edge.
    Handlung = PlayerActionEnum::SACKREITEN;
    AufPlattform = nullptr;
    CollideRect = {15, 12, 75, 108};
    xpos = xposold = droneX - 5.0f;
    ypos = yposold = droneY - 53.0f;
    xspeed = yspeed = xadd = yadd = 0.0f;
    SmokeCount = 1.0f;
    SoundManager.StartFlightMusic();
}

void PlayerClass::PrepareMovement() {
    // DKS - Added so we can limit bounds of accesses to Tiles[][] array here
    int levelsize_x = TileEngine.LEVELSIZE_X;
    int levelsize_y = TileEngine.LEVELSIZE_Y;

    bu = 0;

    // Carrying, camera locks and scripted movement can leave a previously valid pose embedded.
    if (!DoFesteAktion && TileEngine.OverlapsSolidWall(xpos, ypos, CollideRect)) {
        if (!TileEngine.OverlapsSolidWall(xposold, yposold, CollideRect)) {
            xpos = xposold;
            ypos = yposold;
        } else {
            const glm::vec2 directions[] = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}};
            for (int distance = 1; distance <= TILESIZE_X; ++distance) {
                const auto escape = std::find_if(std::begin(directions), std::end(directions), [&](const glm::vec2 &dir) {
                    return !TileEngine.OverlapsSolidWall(xpos + dir.x * distance, ypos + dir.y * distance, CollideRect);
                });
                if (escape != std::end(directions)) {
                    xpos += escape->x * distance;
                    ypos += escape->y * distance;
                    break;
                }
            }
        }
    }

    // Run/landed at a slope?
    //
    if (!OnDrone() && yspeed >= 0.0f)
        bu = CheckSlope();

    if (Handlung == PlayerActionEnum::RADELN) {
        if ((Blickrichtung == DirectionEnum::LINKS && bu & BLOCKWERT_SCHRAEGE_R) ||
            (Blickrichtung == DirectionEnum::RECHTS && bu & BLOCKWERT_SCHRAEGE_L)) {
            bu = TileEngine.BlockUnten(xpos, ypos, xposold, yposold, CollideRect, yspeed >= 0.0f);
            yspeed = -2.0f;
            ypos = TileEngine.ClipWallMotion(ypos, ypos - 1.0f, xpos, CollideRect, false);
        }
    }

    // normal soil
    //
    if (!(bu & BLOCKWERT_SCHRAEGE_L) && !(bu & BLOCKWERT_SCHRAEGE_R)) {
        if (!OnDrone())
            bu = TileEngine.BlockUnten(xpos, ypos, xposold, yposold, CollideRect, yspeed >= 0.0f);
        bu = TileEngine.BlockUntenNormal(xpos, ypos, xposold, yposold, CollideRect);
    } else {
        if (Handlung == PlayerActionEnum::SPRINGEN) {
            Handlung = PlayerActionEnum::STEHEN;
            yspeed = 0.0f;
            JumpAdd = 0.0f;
        }
    }

    // Probes report contacts. The motion sweeps decide where the player may move.
    bl = TileEngine.BlockLinks(xpos, ypos, xposold, yposold, CollideRect);
    br = TileEngine.BlockRechts(xpos, ypos, xposold, yposold, CollideRect);
    bo = TileEngine.BlockOben(xpos, ypos, xposold, yposold, CollideRect);

    // Players under waterfall? Then water droplets are created
    // DKS - Added bounds check for access to Tiles[][] array, eliminated divisions while I was here:
#if 0
    for (int i = int (xpos + CollideRect.left) + 5; i < int (xpos + CollideRect.right) - 5; i+=2)
    {
        if (TileEngine.TileAt(int (i / 20), int (ypos + CollideRect.top + 10) / 20).Block & BLOCKWERT_WASSERFALL)
        {
            if (rand()%50 == 0)
                PartikelSystem.PushPartikel (float (i) + rand()%4, ypos + CollideRect.top + rand()%4 + 10, WASSERTROPFEN);

            if (rand()%200 == 0)
                PartikelSystem.PushPartikel (float (i) + rand()%4, ypos + CollideRect.top + rand()%4 + 10, WATERFUNKE);

            if (rand()%200 == 0)
                PartikelSystem.PushPartikel (float (i) + rand()%4 - 16, ypos + CollideRect.top + rand()%4 + 10 - 16, WATERFLUSH);
        }
    }
#endif  // 0
    // DKS - New version of above with bounds checks, divisions converted to multiplies:
    {
        float tmp_y = ypos + (CollideRect.top + 10);
        int tile_y = tmp_y * (1.0f / TILESIZE_Y);
        if (tile_y >= 0 && tile_y < levelsize_y) {
            for (int i = static_cast<int>(xpos) + CollideRect.left + 5; i < static_cast<int>(xpos) + CollideRect.right - 5; i += 2) {
                float tmp_x = i;
                int tile_x = static_cast<int>(static_cast<float>(i) * (1.0f / TILESIZE_X));
                if (tile_x < 0)
                    continue;
                else if (tile_x >= levelsize_x)
                    break;

                if (TileEngine.TileAt(tile_x, tile_y).Block & BLOCKWERT_WASSERFALL) {
                    if (GetRandom(50) == 0)
                        PartikelSystem.PushPartikel(tmp_x + GetRandom(4), tmp_y + GetRandom(4), WASSERTROPFEN);

                    if (GetRandom(200) == 0)
                        PartikelSystem.PushPartikel(tmp_x + GetRandom(4), tmp_y + GetRandom(4), WATERFUNKE);

                    if (GetRandom(200) == 0)
                        PartikelSystem.PushPartikel(tmp_x + (GetRandom(4) - 16), tmp_y + (GetRandom(4) - 16), WATERFLUSH);
                }
            }
        }
    }

    // Secure old position for collision query
    xposold = xpos;
    yposold = ypos;

    // On an assembly line?
    if (!OnDrone() && (bo & BLOCKWERT_FLIESSBANDL || bu & BLOCKWERT_FLIESSBANDL) && !(bl & BLOCKWERT_WAND))
        xpos -= Timer.sync(11.0f);

    if (!OnDrone() && (bo & BLOCKWERT_FLIESSBANDR || bu & BLOCKWERT_FLIESSBANDR) && !(br & BLOCKWERT_WAND))
        xpos += Timer.sync(11.0f);

    //---------------------------------------------------------------------------
    // Player in normal mode, so no wheel and not riding on the flight drone
    //---------------------------------------------------------------------------

    if (Handlung != PlayerActionEnum::RADELN &&
            Handlung != PlayerActionEnum::RADELN_FALL &&
            Handlung != PlayerActionEnum::SACKREITEN &&
            Handlung != PlayerActionEnum::SURFEN &&
            Handlung != PlayerActionEnum::SURFENCROUCH &&
            Handlung != PlayerActionEnum::SURFENJUMP &&
            Handlung != PlayerActionEnum::DREHEN) {
        const bool stayCrouched = CollideRect.top == CrouchingTop && !HasStandingClearance();
        const bool canCrawl = stayCrouched && !Aktion[AKTION_DUCKEN];

        // Standing animated?
        if (Handlung == PlayerActionEnum::STEHEN) {
            AnimCount += Timer.sync(1.0f);

            if (AnimCount > 1.0f) {
                AnimCount -= 1.0f;
                AnimPhase++;

                if (AnimPhase >= (FRAMES_IDLE * 3) + 44 - 1)
                    AnimPhase = 0;
            }
        }

        // Slowly replenish the wheel energy?
        if (Armour < 0.0f)
            Armour = 0.0f;

        Armour += Timer.sync(0.2f);

        // Or faster?
        if (Handlung == PlayerActionEnum::STEHEN ||
                Handlung == PlayerActionEnum::DUCKEN ||
                Handlung == PlayerActionEnum::SCHIESSEN_O)
            Armour += Timer.sync(1.0f);

        if (Armour > MAX_ARMOUR)
            Armour = MAX_ARMOUR;

        // Turning direction when hitting the ceiling?
        if (bo & BLOCKWERT_WAND || (TileEngine.Zustand == TileStateEnum::LOCKED && ypos <= TileEngine.YOffset)) {
            if (yspeed < 0.0f)
                yspeed = 0.0f;
            JumpAdd = PLAYER_JUMPADDSPEED;
        }

        // Run/jump or flash to the left
        if (Aktion[AKTION_LINKS] &&  // Pressed to the left?
            !Aktion[AKTION_RECHTS])  // And right not?
        {
            if (Handlung == PlayerActionEnum::BLITZEN)  // Lightning and moving the lightning?
            {
                if (BlitzStart >= PLAYER_BLITZ_START)  // Is it possible to move?
                    BlitzWinkel -= Timer.sync(20.0f);
            } else if (Handlung == PlayerActionEnum::BEAMLADEN)  // Moving around and charging the beam?
            {
                BlitzWinkel -= Timer.sync(20.0f);
            } else if (!(bl & BLOCKWERT_WAND))  // No wall in the way?
            {
                Blickrichtung = DirectionEnum::LINKS;   // To the left cuckold
                if (Handlung == PlayerActionEnum::STEHEN)  // Out of standing
                    // Aktion[AKTION_OBEN]  == false &&	// And not aiming upwards?
                    // Aktion[AKTION_UNTEN] == false)		// And not aiming down?
                    AnimPhase = 0;  // start running

                if (Handlung != PlayerActionEnum::SPRINGEN &&  // Not in the air
                    Handlung != PlayerActionEnum::DUCKEN)      // And not ducking?
                    // Aktion[AKTION_OBEN]  == false &&	// And not aiming upwards?
                    // Aktion[AKTION_UNTEN] == false)		// And not aiming down?
                    Handlung = PlayerActionEnum::LAUFEN;  // Then we run =

                if (canCrawl) {
                    xspeed = -PLAYER_MOVESPEED * 0.5f;
                } else if (Handlung != PlayerActionEnum::DUCKEN) {
                    if (!InLiquid) {
                        // on ice?
                        if (bu & BLOCKWERT_EIS) {
                            xspeed -= Timer.sync(PLAYER_ICESPEED);

                            if (xspeed < -PLAYER_MOVESPEED)
                                xspeed = -PLAYER_MOVESPEED;
                        } else

                            // Or normal
                            xspeed = -PLAYER_MOVESPEED;
                    } else
                        xspeed = -PLAYER_MOVESPEED * 2 / 3;  // Slower in water

                    if (GegnerDran)
                        xspeed *= 0.5f;
                }

                if (Handlung != PlayerActionEnum::SPRINGEN && AimingUp() && WalkLock)

                    xspeed = 0.0f;
            }
        }
        // Running/jumping or flashing to the right
        if (Aktion[AKTION_RECHTS] &&  // Pressed to the right?
            !Aktion[AKTION_LINKS])    // And not the left?
        {
            if (Handlung == PlayerActionEnum::BLITZEN)  // Lightning and moving the lightning?
            {
                if (BlitzStart >= PLAYER_BLITZ_START)  // Is it possible to move?
                    BlitzWinkel += Timer.sync(20.0f);
            } else if (Handlung == PlayerActionEnum::BEAMLADEN)  // Moving around and charging the beam?
            {
                BlitzWinkel += Timer.sync(20.0f);
            } else if (!(br & BLOCKWERT_WAND))  // No wall in the way?
            {
                Blickrichtung = DirectionEnum::RECHTS;  // To the right cuckold
                if (Handlung == PlayerActionEnum::STEHEN)  // Out of standing
                    // Aktion[AKTION_OBEN]  == false &&	// Not aiming upwards?
                    // Aktion[AKTION_UNTEN] == false)		// And not aiming down?
                    AnimPhase = 0;  // start running

                if (Handlung != PlayerActionEnum::SPRINGEN &&  // Not in the air
                    Handlung != PlayerActionEnum::DUCKEN)      // And not ducking?
                    // Aktion[AKTION_OBEN]  == false &&		// Not aiming upwards?
                    // Aktion[AKTION_UNTEN] == false)		// And not aiming down?
                    Handlung = PlayerActionEnum::LAUFEN;  // Then we run =

                if (canCrawl) {
                    xspeed = PLAYER_MOVESPEED * 0.5f;
                } else if (Handlung != PlayerActionEnum::DUCKEN) {
                    if (!InLiquid) {
                        // on ice?
                        if (bu & BLOCKWERT_EIS) {
                            xspeed += Timer.sync(PLAYER_ICESPEED);

                            if (xspeed > PLAYER_MOVESPEED)
                                xspeed = PLAYER_MOVESPEED;
                        } else

                            // Or normal
                            xspeed = PLAYER_MOVESPEED;
                    } else
                        xspeed = PLAYER_MOVESPEED * 2 / 3;  // Slower in water

                    if (GegnerDran)
                        xspeed *= 0.5f;
                }

                if (Handlung != PlayerActionEnum::SPRINGEN && AimingUp() && WalkLock)
                    xspeed = 0.0f;
            }
        }

        // The wall in the way?
        if (((Aktion[AKTION_LINKS] && (bl & BLOCKWERT_WAND)) || (Aktion[AKTION_RECHTS] && (br & BLOCKWERT_WAND))) &&
            !(bu & BLOCKWERT_SCHRAEGE_L) && !(bu & BLOCKWERT_SCHRAEGE_R))

        {
            if (Handlung == PlayerActionEnum::LAUFEN) {
                Handlung = PlayerActionEnum::STEHEN;
                AnimPhase = 0;
            }
            xspeed = 0.0f;
        }

        // Pressed right/left? stop, because you can't go backward AND forward =)
        if (Aktion[AKTION_LINKS] && Aktion[AKTION_RECHTS]) {
            if ((Handlung != PlayerActionEnum::SPRINGEN || JumpPossible) &&
                    Handlung != PlayerActionEnum::BLITZEN &&
                    Handlung != PlayerActionEnum::BEAMLADEN) {
                AnimPhase = 0;
                Handlung = PlayerActionEnum::STEHEN;
            }
        }

        // With no keyboard input, the player stands quietly
        if (!Aktion[AKTION_LINKS] && !Aktion[AKTION_RECHTS] &&
                Handlung != PlayerActionEnum::SPRINGEN &&
                Handlung != PlayerActionEnum::BLITZEN &&
                Handlung != PlayerActionEnum::PISSEN &&
                Handlung != PlayerActionEnum::BEAMLADEN && ShotDelay <= 0.5f) {
            if (Handlung != PlayerActionEnum::SPRINGEN)
                Handlung = PlayerActionEnum::STEHEN;
            // AnimPhase = 0;
        }

        // Slowly sink into the sump
        uint32_t busumpf = TileEngine.BlockUnten(xpos, ypos, xposold, yposold, CollideRect, yspeed >= 0.0f);
        if (busumpf & BLOCKWERT_SUMPF || bl & BLOCKWERT_SUMPF || br & BLOCKWERT_SUMPF) {
            if (!Aktion[AKTION_JUMP])
                JumpPossible = true;

            if (!(busumpf & BLOCKWERT_WAND) && yspeed >= 0.0f)
                ypos += Timer.sync(4.0f);

            if (Handlung == PlayerActionEnum::SPRINGEN && yspeed >= 0.0f)
                Handlung = PlayerActionEnum::LAUFEN;
        }

        // Jump only from the ground
        if (Aktion[AKTION_JUMP] && JumpPossible && !stayCrouched) {
            int save = AnimPhase;  // For sump

            SoundManager.StopWave(SOUND::BEAMLOAD + SoundOff);
            JumpPossible = false;
            AnimPhase = 2;  // Start the jump
            Handlung = PlayerActionEnum::SPRINGEN;
            JumpStart = ypos;
            yspeed = -PLAYER_MAXJUMPSPEED;

            JumpAdd = 0.0f;

            // Then you can't jump that high.
            if (GegnerDran) {
                yspeed *= 0.5f;
                JumpAdd = PLAYER_JUMPADDSPEED;
            }

            if (AufPlattform != nullptr) {
                GegnerMushroom *pTemp;

                if (AufPlattform->GegnerArt == MUSHROOM) {
                    pTemp = reinterpret_cast<GegnerMushroom *>(AufPlattform);
                    pTemp->PlayerJumps(this);
                }

                AufPlattform = nullptr;
            }

            // Blubbersound while jumping in the water
            // DKS - Added function WaveIsPlaying() to SoundManagerClass:
            // if (InLiquid == true &&
            //        SoundManager.its_Sounds[SOUND::DIVE]->isPlaying == false)
            //    SoundManager.PlayWave(100, rand()%255, 8000 + SDL_rand(4000), SOUND::DIVE);
            if (InLiquid && !SoundManager.WaveIsPlaying(SOUND::DIVE))
                SoundManager.PlayWave(50, 128, 8000 + SDL_rand(4000), SOUND::DIVE);

            // Then raise a few pixels and fall down again.
            if (bu & BLOCKWERT_SUMPF) {
                ypos -= 15.0f;

                // Not out of the swamp yet? Then fall right back down
                // DKS - Rewrote BlockSlopes function to only take the parameters it uses:
                bu = CheckSlope();
                if (bu & BLOCKWERT_SUMPF) {
                    // yspeed = 0.0f;
                    JumpPossible = false;
                    AnimPhase = save;
                    // Handlung = PlayerActionEnum::STEHEN;
                }
            }
        }

        // Is a jump possible? (If the player comes back on the floor)
        if ((bu & BLOCKWERT_SUMPF) || (bu & BLOCKWERT_WAND) || (bu & BLOCKWERT_PLATTFORM) ||
            (bu & BLOCKWERT_SCHRAEGE_L) || (bu & BLOCKWERT_SCHRAEGE_R) || AufPlattform != nullptr) {
            if (!(bu & BLOCKWERT_SCHRAEGE_L) && !(bu & BLOCKWERT_SCHRAEGE_R)) {
                if (yspeed > 0.0f) {
                    // Continue flashing at lightning, otherwise switch to "STEHEN"
                    //
                    if (Handlung != PlayerActionEnum::BLITZEN) {
                        Handlung = PlayerActionEnum::STEHEN;
                        AnimPhase = 0;
                    }

                    // Remaining standing
                    yspeed = 0.0f;
                    SoundManager.PlayWave(100, 128, 11025, SOUND::LANDEN);
                    PartikelSystem.PushPartikel(xpos + 20, ypos + 60, SMOKE);
                }
            } else
                // DKS - Rewrote BlockSlopes function to only take the parameters it uses:
                bu = CheckSlope();

            if (!JumpPossible && !Aktion[AKTION_JUMP] && yspeed >= 0.0f)
                JumpPossible = true;
        }

        // No block under the player and no lift?
        if (AufPlattform == nullptr &&
                Handlung != PlayerActionEnum::SPRINGEN &&
                yspeed >= 0.0f && (!(bu & BLOCKWERT_WAND)) &&
                (!(bu & BLOCKWERT_PLATTFORM)) && (!(bu & BLOCKWERT_SUMPF)) &&
                (!(bl & BLOCKWERT_SCHRAEGE_L)) && (!(bl & BLOCKWERT_SCHRAEGE_R)) &&
                (!(br & BLOCKWERT_SCHRAEGE_L)) && (!(br & BLOCKWERT_SCHRAEGE_R)) &&
                (!(bu & BLOCKWERT_SCHRAEGE_L)) && (!(bu & BLOCKWERT_SCHRAEGE_R))) {
            JumpPossible = false;

            if (Handlung != PlayerActionEnum::BLITZEN) {
                Handlung = PlayerActionEnum::SPRINGEN;
                AnimPhase = 0;
                // yspeed    = 0.5f;
            }

            if ((Handlung == PlayerActionEnum::BLITZEN && yspeed == 0.0f))
                yspeed = 0.5f;

            JumpAdd = PLAYER_JUMPADDSPEED;
        }

        // On the ground and not in the swamp or damage tile?
        if (Handlung != PlayerActionEnum::SPRINGEN &&
                AufPlattform == nullptr && !(bo & BLOCKWERT_SUMPF) && !(bu & BLOCKWERT_SUMPF) &&
                !(bl & BLOCKWERT_SUMPF) && !(br & BLOCKWERT_SUMPF) && !(bo & BLOCKWERT_SCHADEN) &&
                !(bu & BLOCKWERT_SCHADEN) && !(bl & BLOCKWERT_SCHADEN) && !(br & BLOCKWERT_SCHADEN)) {
            JumpxSave = xpos;
            JumpySave = ypos;
        }

        if (stayCrouched || (Aktion[AKTION_DUCKEN] && JumpPossible &&
                             Handlung != PlayerActionEnum::BEAMLADEN && Handlung != PlayerActionEnum::BLITZEN)) {
            Handlung = PlayerActionEnum::DUCKEN;
            CollideRect.top = CrouchingTop;
        } else {
            CollideRect.top = StandingTop;
            if (Handlung == PlayerActionEnum::DUCKEN)
                Handlung = PlayerActionEnum::STEHEN;
        }

        // Lightning shoot? (only when on the ground)
        if (Aktion[AKTION_BLITZ] && JumpPossible && !stayCrouched) {
            // Charging Lightning?
            if (Aktion[AKTION_SHOOT] && Handlung != PlayerActionEnum::BEAMLADEN) {
                SoundManager.PlayWave(100, 128, 9000, SOUND::BEAMLOAD + SoundOff);

                PlayFeedback(FFE_BLITZ);

                Handlung = PlayerActionEnum::BEAMLADEN;
                BlitzStart = 5.0f;
                AnimPhase = 0;
                if (Blickrichtung == DirectionEnum::LINKS)  // Lightning new depending on the direction of view
                    BlitzWinkel = 270.0f;       // Straight line straight
                else
                    BlitzWinkel = 90.0f;

                if (Aktion[AKTION_OBEN]) {
                    Blickrichtung = Direction::invert(Blickrichtung);
                    BlitzWinkel = 0.0f;
                }
            }

            else

                if (Handlung != PlayerActionEnum::BLITZEN &&
                    Handlung != PlayerActionEnum::BEAMLADEN)  // Is the lightning going to start?
                {
                    BlitzStart = 0.0f;
                    BeamCount = 0.1f;
                    AnimPhase = 0;
                    Handlung = PlayerActionEnum::BLITZEN;
                    changecount = 0.0f;

                    // Lightning start sound
                    SoundManager.PlayWave(100, 128, SDL_rand(500) + 18025, SOUND::BLITZSTART + SoundOff);

                    if (Blickrichtung == DirectionEnum::LINKS)  // Lightning new depending on the direction of view
                        BlitzWinkel = 270.0f;       // Straight line straight
                    else
                        BlitzWinkel = 90.0f;
                }
        }

        if (!Aktion[AKTION_BLITZ] && Handlung == PlayerActionEnum::BLITZEN) {
            // Then switch to jump animation.
            //
            if (yspeed > 0.0f) {
                Handlung = PlayerActionEnum::SPRINGEN;
            }

            // Then, depending on the current direction of view, put it right.
            //
            else {
                if (AnimPhase >= 9 && AnimPhase <= 18)
                    Blickrichtung = Direction::invert(Blickrichtung);

                Handlung = PlayerActionEnum::STEHEN;
            }

            AnimPhase = 0;
        }

        // Turning into the wheel?
        if (JumpPossible && Aktion[AKTION_POWERLINE] && Aktion[AKTION_DUCKEN] && Armour > 5.0f) {
            Handlung = PlayerActionEnum::RADELN;
            blockedWheelSteer = 0;
            AnimPhase = 0;
            AnimCount = 0.0f;
            CollideRect.left = 20;  // New wheel dimensions
            CollideRect.top = RollingTop;
            CollideRect.right = 50;
            CollideRect.bottom = 79;
            PowerLinePossible = false;
        }

        // Release Gelooped Flash Sound
        if (Handlung == PlayerActionEnum::BLITZEN) {
            // Play Flash Sound if it is not already playing
            // DKS - Added function WaveIsPlaying() to SoundManagerClass:
            // if (BlitzStart >= PLAYER_BLITZ_START &&
            //        true == SoundManager.InitSuccessfull &&
            //        SoundManager.its_Sounds[SOUND::BLITZ + SoundOff]->isPlaying == false)
            if (BlitzStart >= PLAYER_BLITZ_START && !SoundManager.WaveIsPlaying(SOUND::BLITZ + SoundOff)) {
                SoundManager.PlayWave(100, 128, 11025, SOUND::BLITZ + SoundOff);
                PlayFeedback(FFE_BLITZ);
            }
        }
        // DKS - Added function WaveIsPlaying() to SoundManagerClass:
        // else if (true == SoundManager.InitSuccessfull &&
        //         SoundManager.its_Sounds[SOUND::BLITZ + SoundOff]->isPlaying == true)
        else if (SoundManager.WaveIsPlaying(SOUND::BLITZ + SoundOff)) {
            SoundManager.StopWave(SOUND::BLITZ + SoundOff);
            SoundManager.PlayWave(100, 128, SDL_rand(1000) + 11025, SOUND::BLITZENDE + SoundOff);
            if (const auto *joystick = GetJoystick())
                joystick->StopForceFeedbackEffect(FFE_BLITZ);
        }

        // Align players with lightning direction
        if (Handlung == PlayerActionEnum::BLITZEN) {
            // Delay in flashing
            if (BlitzStart < PLAYER_BLITZ_START)
                BlitzStart += Timer.sync(1.0f);
            else {

                float Winkel = BlitzWinkel - 270.0f;  // 270° when cucking to the left = Animation phase 0
                if (Winkel < 0.0f)
                    Winkel += 360.0f;

                // Reversing angles depending on direction
                if (Blickrichtung == DirectionEnum::LINKS)
                    Winkel = 360.0f - Winkel;
                else
                    Winkel = 180 + Winkel;

                AnimPhase = static_cast<int>((Winkel + 0.0f) / 10.0f) % FRAMES_SURROUND;
            }
        }

        // Beam loading and setting the right animation phase
        //
        if (Handlung == PlayerActionEnum::BEAMLADEN) {
            // The longer the flash, the faster the beam charges
            if (BlitzStart < PLAYER_BEAM_MAX)
                BlitzStart += Timer.sync(static_cast<float>(CurrentWeaponLevel[3]) * 1.0f);

            float Winkel = BlitzWinkel - 270.0f;  // 270° when cucking to the left = Animation phase 0
            if (Winkel < 0.0f)
                Winkel += 360.0f;

            // Reversing angles depending on direction
            if (Blickrichtung == DirectionEnum::LINKS)
                Winkel = 360.0f - Winkel;
            else
                Winkel = 180 + Winkel;

            AnimPhase = static_cast<int>((Winkel + 0.0f) / 10.0f) % FRAMES_SURROUND;

            // Shooting beams
            if (!Aktion[AKTION_BLITZ] || !Aktion[AKTION_SHOOT]) {
                Handlung = PlayerActionEnum::STEHEN;
                SoundManager.StopWave(SOUND::BEAMLOAD + SoundOff);
                if (const auto *joystick = GetJoystick())
                    joystick->StopForceFeedbackEffect(FFE_BLITZ);

                if (BlitzStart >= 20.0f) {
                    Projectiles.PushBlitzBeam(static_cast<int>(BlitzStart), BlitzWinkel, this);
                    SoundManager.PlayWave(100, 128, 7000, SOUND::BLITZENDE + SoundOff);
                    SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::BLITZENDE + SoundOff);
                    SoundManager.PlayWave(100, 128, 10000, SOUND::EXPLOSION3);
                }

                // depending on the orientation of the weapon in the right direction
                //
                if (AnimPhase >= 12 && AnimPhase <= 24)
                    Blickrichtung = Direction::invert(Blickrichtung);
            }
        }

        // Piss-Animation
        //
        if (Handlung == PlayerActionEnum::PISSEN) {
            AnimCount += Timer.sync(1.0f);

            if (AnimCount > 1.0f) {
                AnimCount = 0.0f;
                AnimPhase++;

                if (AnimPhase > 2)
                    AnimCount = -1.0f;

                if (AnimPhase == 11)
                    AnimCount = -2.0f;
            }

            if (AnimPhase == 16)
                AnimPhase = 3;
        }
    }

    else

        //--------------------
        // Rumbling as a wheel
        //--------------------

        if (Handlung == PlayerActionEnum::RADELN || Handlung == PlayerActionEnum::RADELN_FALL)

    {
        // Drawing off wheel energy
        if (!WheelMode)
            Armour -= Timer.sync(2.5f);

        if (Armour < 0.0f)
            Armour = 0.0f;

        // Shooting Powerline?
        if (Aktion[AKTION_POWERLINE] && PowerLinePossible && PowerLines > 0) {
            UsePowerline();
        }

        // Do you fire a SmartBomb?
        if (Aktion[AKTION_SMARTBOMB] && PowerLinePossible && SmartBombs > 0) {
            SoundManager.PlayWave(100, 128, 8000, SOUND::POWERLINE);
            PowerLinePossible = false;  // Detent button
            SmartBombs--;               // Reducing SmartBombs

            Projectiles.PushProjectile(xpos + 40.0f - 32.0f, ypos + 55.0f - 32.0f, SMARTBOMB, this);
        }

        // Then we can shoot a powerline again
        if (!Aktion[AKTION_POWERLINE] && !Aktion[AKTION_SMARTBOMB])
            PowerLinePossible = true;

        const bool supported = AufPlattform || (bu & (BLOCKWERT_WAND | BLOCKWERT_PLATTFORM |
                                                        BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R));
        const int steer = int(Aktion[AKTION_RECHTS]) - int(Aktion[AKTION_LINKS]);
        // Continuing to hold toward the wall must not cancel a rebound on the next tick.
        if (steer != blockedWheelSteer)
            blockedWheelSteer = 0;
        if ((Handlung == PlayerActionEnum::RADELN || supported) && steer && !blockedWheelSteer)
            Blickrichtung = steer < 0 ? DirectionEnum::LINKS : DirectionEnum::RECHTS;

        if (Handlung != PlayerActionEnum::RADELN_FALL && !supported) {
            Handlung = PlayerActionEnum::RADELN_FALL;
            yspeed = 0.5f;
            JumpAdd = PLAYER_JUMPADDSPEED;
        }

        // Back on the ground?
        if (Handlung == PlayerActionEnum::RADELN_FALL &&
            ((AufPlattform != nullptr) || (bu & BLOCKWERT_WAND) || (bu & BLOCKWERT_PLATTFORM))) {
            if (yspeed > 2.0f)
                PartikelSystem.PushPartikel(xpos + 20, ypos + 60, SMOKE);

            if (yspeed > 0.0f) {
                yspeed = -yspeed * 2 / 3;  // Hop-off products

                if (yspeed > -5.0f)  // or, if appropriate, again
                {
                    // Continue to crawl normally
                    yspeed = 0.0f;
                    JumpAdd = 0.0f;
                    Handlung = PlayerActionEnum::RADELN;
                    TileEngine.BlockUnten(xpos, ypos, xposold, yposold, CollideRect, true);
                } else {
                    AufPlattform = nullptr;
                    SoundManager.PlayWave(100, 128, 11025, SOUND::LANDEN);
                }
            }
        }

        const float rollSpeed = InLiquid ? 30.0f : 40.0f;
        xspeed = rollSpeed * Direction::asInt(Blickrichtung);

        // Stay rolled while under an overhang, including after the armor runs out.
        if ((Armour <= 0.0f || Aktion[AKTION_JUMP]) && HasStandingClearance()) {
            AnimPhase = 0;

            // Turned back to the ground?
            if (Armour <= 0.0f && ((bu & BLOCKWERT_WAND) || (bu & BLOCKWERT_PLATTFORM)))
                Handlung = PlayerActionEnum::STEHEN;

            // or in the air or by jump
            else
                Handlung = PlayerActionEnum::SPRINGEN;  // No, then in the air

            CollideRect.top = StandingTop;
            if (Armour < 0.0f)
                Armour = 0.0f;
        }
    }

    else

    //------------------------
    // Ride the flight drone
    //------------------------

    if (OnDrone()) {
        bool BeideFrei = true;
        for (int p = 0; p < NUMPLAYERS; p++)
            if (Player[p].FesteAktion > -1)
                BeideFrei = false;

        const float scroll = !FlugsackFliesFree && Riding() && BeideFrei ? PLAYER_FLUGSACKSPEED : 0.0f;

        JumpySave = ypos;
        JumpxSave = xpos;

        // Fly out of the bottom? Then reset
        if (IsInvulnerable() && ypos > TileEngine.YOffset + 475.0f) {
            ypos = TileEngine.YOffset + 470.0f;
            yadd = -25.0f;
        }
        if (ypos > TileEngine.YOffset + 475.0f) {
            SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
            xpos = JumpxSave;  // Re-establish the old position if
            ypos = JumpySave;  // The player eg fell down an abyss
            xposold = JumpxSave;
            yposold = JumpySave;
            Energy = 0.0f;
        }

        // Creating smoke on the airbag
        SmokeCount -= Timer.sync(1.0f);
        if (SmokeCount < 0.0f) {
            SmokeCount += 0.1f;

            // When riding
            if (Handlung == PlayerActionEnum::SACKREITEN) {
                if (Blickrichtung == DirectionEnum::LINKS)
                    PartikelSystem.PushPartikel(xpos + 72, ypos + 100, FLUGSACKSMOKE2);
                else
                    PartikelSystem.PushPartikel(xpos - 2, ypos + 100, FLUGSACKSMOKE);
            }

            // or when turning,
            if (Handlung == PlayerActionEnum::DREHEN) {
                if (Blickrichtung == DirectionEnum::LINKS) {
                    PartikelSystem.PushPartikel(xpos + 70 - AnimPhase * 10, ypos + 100, FLUGSACKSMOKE2);
                    PartikelSystem.PushPartikel(xpos + 87 - AnimPhase * 10, ypos + 100, FLUGSACKSMOKE);
                } else {
                    PartikelSystem.PushPartikel(xpos + 4 + (AnimPhase - 10) * 10, ypos + 100, FLUGSACKSMOKE);
                    PartikelSystem.PushPartikel(xpos - 20 + (AnimPhase - 10) * 10, ypos + 100, FLUGSACKSMOKE2);
                }
            }
        }

        // Reversing
        if (Handlung == PlayerActionEnum::DREHEN) {
            AnimCount += Timer.sync(1.2f);

            if (AnimCount > 0.6f) {
                AnimCount -= 0.6f;
                AnimPhase++;

                // Finished turned?
                if (AnimPhase == AnimEnde) {
                    AnimEnde = 0;
                    Handlung = PlayerActionEnum::SACKREITEN;

                    if (Blickrichtung == DirectionEnum::RECHTS) {
                        AnimPhase = 0;
                        Blickrichtung = DirectionEnum::LINKS;
                    } else {
                        AnimPhase = 10;
                        Blickrichtung = DirectionEnum::RECHTS;
                    }
                }
            }
        }

        // Flying on the left
        if (Aktion[AKTION_LINKS] == true && Aktion[AKTION_RECHTS] == false) {
            xadd -= Timer.sync(10.0f);

            // Turning?
            if (Aktion[AKTION_SHOOT] == false && Handlung == PlayerActionEnum::SACKREITEN &&
                    Blickrichtung == DirectionEnum::RECHTS) {
                Handlung = PlayerActionEnum::DREHEN;
                AnimEnde = 19;
                AnimCount = 0.0f;
                AnimPhase = 10;
            }
        }

        // Flying on the right
        if (Aktion[AKTION_RECHTS] == true && Aktion[AKTION_LINKS] == false) {
            xadd += Timer.sync(10.0f);

            // Turning?
            if (Aktion[AKTION_SHOOT] == false && Handlung == PlayerActionEnum::SACKREITEN &&
                    Blickrichtung == DirectionEnum::LINKS) {
                Handlung = PlayerActionEnum::DREHEN;
                AnimEnde = 9;
                AnimCount = 0.0f;
                AnimPhase = 0;
            }
        }

        // Flying high
        if ((Aktion[AKTION_OBEN] == true || Aktion[AKTION_JUMP] == true) && Aktion[AKTION_DUCKEN] == false)
            yadd -= Timer.sync(10.0f);

        // Flying down
        if (Aktion[AKTION_DUCKEN] == true && Aktion[AKTION_OBEN] == false)
            yadd += Timer.sync(10.0f);

        // Brake movement
        if (!Aktion[AKTION_LINKS] && !Aktion[AKTION_RECHTS]) {
            if (xadd < 0.0f) {
                xadd += Timer.sync(4.0f);
                if (xadd > 0.0f)
                    xadd = 0.0f;
            }

            if (xadd > 0.0f) {
                xadd -= Timer.sync(4.0f);
                if (xadd < 0.0f)
                    xadd = 0.0f;
            }
        }

        if (!Aktion[AKTION_OBEN] && !Aktion[AKTION_DUCKEN]) {
            if (yadd < 0.0f) {
                yadd += Timer.sync(4.0f);
                if (yadd > 0.0f)
                    yadd = 0.0f;
            }

            if (yadd > 0.0f) {
                yadd -= Timer.sync(4.0f);
                if (yadd < 0.0f)
                    yadd = 0.0f;
            }
        }

        // Check speed limits
        xadd = std::clamp(xadd, -25.0f, 25.0f);
        yadd = std::clamp(yadd, -25.0f, 25.0f);

        xspeed = xadd;
        // Sweep the combined input and scroll displacement once. A ceiling
        // should cancel upward thrust without affecting sideways control.
        float targetY = ypos + Timer.sync(yadd - scroll);
        if (BeideFrei && targetY < TileEngine.YOffset && targetY < ypos) {
            targetY = std::min(ypos, TileEngine.YOffset);
            if (yadd < 0.0f)
                yadd = 0.0f;
        }
        const float clippedY = TileEngine.ClipVerticalMotion(ypos, targetY, xpos, CollideRect);
        if (clippedY != targetY && (targetY - ypos) * yadd > 0.0f)
            yadd = 0.0f;
        ypos = clippedY;

        // Keep the dismount trigger at the original rider height.
        const RECT_struct sensor{CollideRect.left, 79, CollideRect.right, 81};
        if (TileEngine.OverlapsBlock(xpos, ypos, sensor, BLOCKWERT_WENDEPUNKT)) {
            CollideRect = {20, StandingTop, 50, 79};
            xadd = yadd = 0.0f;
            Handlung = PlayerActionEnum::SPRINGEN;
            AnimPhase = 0;
            yspeed = -PLAYER_MAXJUMPSPEED;
            JumpAdd = PLAYER_JUMPADDSPEED;
            AufPlattform = nullptr;

            // crashing flight drone adds
            Gegner.PushGegner(xpos, ypos + 20, FLUGSACK, 99, 0, false);

            FlugsackFliesFree = true;
            TileEngine.Zustand = TileStateEnum::SCROLLBAR;

            if (std::none_of(Player, Player + NUMPLAYERS, [](const PlayerClass &p) { return p.OnDrone(); })) {
                SoundManager.FadeSong(MUSIC::FLUGSACK, -2.0f, 0, true);
                SoundManager.FadeSong(MUSIC::STAGEMUSIC, 2.0f, 100, true);
            }
        }
    }

    //-------------------------
    // Standing on the Surfboard
    //-------------------------

    // DKS - This appears never to have been implemented (no image for it) so disabled it:
#if 0
    if (Handlung == PlayerActionEnum::SURFEN     ||
            Handlung == PlayerActionEnum::SURFENJUMP ||
            Handlung == PlayerActionEnum::SURFENCROUCH)
    {
        static float Antrieb = 0.0f;

        // At the first jump-up, the board goes off shortly
        if (JumpedOnSurfboard == true)
        {
            JumpedOnSurfboard = false;
            xadd = 30.0f;
        }

        // Move players and levels (if not at the end boss or if level scrollable)
        //
        xpos               += Timer.sync(AutoScrollspeed);
        TileEngine.XOffset += Timer.sync(AutoScrollspeed);

        if (Handlung == PlayerActionEnum::SURFENCROUCH)
            Handlung = PlayerActionEnum::SURFEN;

        // Ducks
        if (Aktion[AKTION_DUCKEN] == true  &&
                Aktion[AKTION_LINKS]  == false &&
                Aktion[AKTION_RECHTS] == false &&
                JumpPossible == true           &&
                Handlung !=PlayerActionEnum:: BLITZEN)
        {
            Handlung = PlayerActionEnum::SURFENCROUCH;
            CollideRect.top = 32;	// In Ducken, the upper block boundary is lower
        }

        // Jump only from the ground
        if (Aktion[AKTION_JUMP] && JumpPossible == true)
        {
            Handlung = PlayerActionEnum::SURFENJUMP;
        }

        // Surf left
        if (Aktion[AKTION_LINKS] == true && Aktion[AKTION_RECHTS]== false)
            xadd -= Timer.sync(12.0f);

        // Surfing on the right
        if (Aktion[AKTION_RECHTS] == true && Aktion[AKTION_LINKS]== false)
        {
            xadd += Timer.sync(12.0f);
            Antrieb -= Timer.sync(1.0f);

            // Generate propulsion flame
            //
            if (Antrieb < 0.0f)
            {
                PartikelSystem.PushPartikel (xpos - 10, ypos + 60 + rand()%6, ROCKETSMOKE);
                Antrieb += 0.1f;
            }
        }

        // Brake movement
        if (!Aktion[AKTION_LINKS] && !Aktion[AKTION_RECHTS]) xadd *= 0.99f;

        // Check speed limits
        if (xadd >  25.0f) xadd =  25.0f;
        if (xadd < -25.0f) xadd = -25.0f;

        xspeed = xadd;
    }
#endif  // 0
}

void PlayerClass::AnimatePlayer() {
    if (Handlung == PlayerActionEnum::EXPLODIEREN || Handlung == PlayerActionEnum::TOT)
        return;

    static float look;  // See up/down
    const bool flying = FreeFlight();
    if (flying)
        PrepareFlight();
    else
        PrepareMovement();

    //----------------------
    // Shooting Powerline?
    //----------------------

    if (Aktion[AKTION_POWERLINE] == true && Aktion[AKTION_DUCKEN] == false && PowerLinePossible == true &&
        PowerLines > 0) {
        UsePowerline();
    }

    //---------------------
    // Do you fire a SmartBomb?
    //---------------------

    if (Aktion[AKTION_SMARTBOMB] == true && PowerLinePossible == true && SmartBombs > 0) {
        SoundManager.PlayWave(100, 128, 8000, SOUND::POWERLINE);
        PowerLinePossible = false;  // Detent button
        SmartBombs--;               // Reducing SmartBombs

        Projectiles.PushProjectile(xpos + 40 - 32, ypos + 35 - 32, SMARTBOMB, this);
    }

    //--------------------------------------------------------------------
    // Then we can shoot a powerline again
    //--------------------------------------------------------------------

    if (Aktion[AKTION_POWERLINE] == false && Aktion[AKTION_GRANATE] == false && Aktion[AKTION_SMARTBOMB] == false)
        PowerLinePossible = true;

    // --------------------------------
    // Cucking up/down or aiming
    // --------------------------------

    UpdateAimPose();

    if ((!Aktion[AKTION_OBEN] && !Aktion[AKTION_UNTEN]) ||
            NUMPLAYERS == 2 || TileEngine.Zustand != TileStateEnum::SCROLLBAR)
        look = 0.0f;

    if (TileEngine.Zustand == TileStateEnum::SCROLLBAR && NUMPLAYERS < 2 &&
            Handlung != PlayerActionEnum::SACKREITEN &&
            Handlung != PlayerActionEnum::DREHEN &&
            Handlung != PlayerActionEnum::SURFEN &&
            Handlung != PlayerActionEnum::SURFENJUMP &&
            Handlung != PlayerActionEnum::SURFENCROUCH) {
        // The player is on the ground?
        //

        if (Handlung != PlayerActionEnum::SPRINGEN) {
            // High scrolling / aiming upwards
            if (Aktion[AKTION_OBEN]) {
                look += Timer.sync(1.0f);

                if (look > 5.0f) {
                    if (TileEngine.YOffset > ypos - 400.0f)
                        TileEngine.YOffset -= Timer.sync(19.0f);
                    else
                        TileEngine.YOffset = ypos - 400.0f;
                }
            }

            // Scroll down or aim down
            if (Aktion[AKTION_UNTEN]) {
                look += Timer.sync(1.0f);

                if (look > 5.0f || !Aktion[AKTION_DUCKEN]) {
                    if (TileEngine.YOffset < ypos - 40.0f)
                        TileEngine.YOffset += Timer.sync(19.0f);
                    else
                        TileEngine.YOffset = ypos - 40.0f;
                }
            }
        }

        else {
            if (ypos - TileEngine.YOffset < SCROLL_BORDER_EXTREME_TOP)
                TileEngine.YOffset = ypos - SCROLL_BORDER_EXTREME_TOP;

            if (ypos - TileEngine.YOffset > SCROLL_BORDER_EXTREME_BOTTOM && yspeed > 0.0f)
                TileEngine.YOffset = ypos - SCROLL_BORDER_EXTREME_BOTTOM;
        }

        // Extremely marginal checking again.
        if (Handlung != PlayerActionEnum::SACKREITEN && Handlung != PlayerActionEnum::DREHEN) {
            if (ypos - TileEngine.YOffset < 40)
                TileEngine.YOffset = ypos - 40;
            if (ypos - TileEngine.YOffset > 380)
                TileEngine.YOffset = ypos - 380;
        }
    }

    // Elevator has other limits
    if (Riding() == false && TileEngine.IsElevatorLevel == true && ypos - TileEngine.YOffset > 300)
        TileEngine.YOffset = ypos - 300;

    // -----------------
    // Animate players
    // -----------------

    // Does the player have a shield?

    if (Shield > 0.0f)
        Shield -= Timer.sync(0.4f);

    //-----------------------------------------------
    // extracting energy

    if ((bo & BLOCKWERT_SCHADEN) || (bu & BLOCKWERT_SCHADEN) || (bl & BLOCKWERT_SCHADEN) || (br & BLOCKWERT_SCHADEN)) {
        switch (Skill) {
            case SKILL_EASY:     DamagePlayer(Timer.sync(10.0f)); break;
            case SKILL_MEDIUM:   DamagePlayer(Timer.sync(20.0f)); break;
            case SKILL_HARD:     DamagePlayer(Timer.sync(30.0f)); break;
            case SKILL_HURRICAN: DamagePlayer(Timer.sync(40.0f)); break;
        }

        if ((Handlung == PlayerActionEnum::RADELN || Handlung == PlayerActionEnum::RADELN_FALL) && WheelMode == false)
            Armour -= Timer.sync(5.0f);
    }

    //-----------------------------------------------
    // Test whether the player is in the water

    // Collision probes also sample tiles outside the body. Ignore contact at
    // the soles and keep a small margin on exit to prevent surface chatter.
    auto submerged = CollideRect;
    submerged.bottom -= InLiquid ? 1 : 5;
    if (TileEngine.OverlapsBlock(xpos, ypos, submerged, BLOCKWERT_LIQUID)) {
        // Just jumped into liquid?
        if (InLiquid == false) {
            if (Handlung == PlayerActionEnum::SPRINGEN || Handlung == PlayerActionEnum::RADELN_FALL) {
                for (int i = 0; i < 12; i++)
                    PartikelSystem.PushPartikel(xpos + 18.0f + static_cast<float>(GetRandom(20)),
                                                ypos - 25.0f + static_cast<float>(CollideRect.bottom), WASSER_SPRITZER2);

                WinkelUebergabe = -1.0f;
                for (int i = 0; i < 15; i++)
                    PartikelSystem.PushPartikel(xpos + 10.0f + static_cast<float>(GetRandom(40)),
                                                ypos + static_cast<float>(CollideRect.bottom + GetRandom(20)),
                                                BUBBLE);
            }

            InLiquid = true;
            if (!SoundManager.WaveIsPlaying(SOUND::WATERIN))
                SoundManager.PlayWave(65, 128, 10000 + SDL_rand(2050), SOUND::WATERIN);
        }
    } else {
        // Raised out of the water?
        if (InLiquid == true) {
            // Which Liquid Type?
            // if (bu & BLOCKWERT_WASSER) spritzertype = WASSER_SPRITZER;
            // if (bu & BLOCKWERT_LAVA)   spritzertype = LAVA_SPRITZER;

            if (Handlung == PlayerActionEnum::SPRINGEN || Handlung == PlayerActionEnum::RADELN_FALL) {
                for (int i = 0; i < 12; i++)
                    PartikelSystem.PushPartikel(xpos + 10.0f + static_cast<float>(GetRandom(20)),
                                                ypos - 25.0f + static_cast<float>(CollideRect.bottom), WASSER_SPRITZER2);
            }

            if (!SoundManager.WaveIsPlaying(SOUND::WATEROUT))
                SoundManager.PlayWave(65, 128, 10000 + SDL_rand(2050), SOUND::WATEROUT);
            InLiquid = false;
        }
    }

    // Players in the Water
    if (InLiquid == true) {
        // Blubbing bubbles are created
        // DKS - No need to do two separate rand()%500 calculations, also added
        //      function WaveIsPlaying to SoundManagerClass:
        // if (rand()%500 == 0)
        //    PartikelSystem.PushPartikel(xpos+30, ypos+20, BUBBLE);

        //// If necessary, play diving noises
        // if (rand()%500 == 0 &&
        //        SoundManager.its_Sounds[SOUND::DIVE]->isPlaying == false)
        //    SoundManager.PlayWave(100, rand()%255, 8000 + SDL_rand(4000), SOUND::DIVE);
        if (GetRandom(500) == 0) {
            PartikelSystem.PushPartikel(xpos + 30.0f, ypos + 20.0f, BUBBLE);
            // If necessary, play diving noises
            if (!SoundManager.WaveIsPlaying(SOUND::DIVE))
                SoundManager.PlayWave(50, 128, 8000 + SDL_rand(4000), SOUND::DIVE);
        }
    }

    // Going obliquely?
    if ((Handlung == PlayerActionEnum::SCHIESSEN_LO || Handlung == PlayerActionEnum::SCHIESSEN_RO) && WalkLock == false) {
        // Next animation phase?
        AnimCount += Timer.sync(1.0f);
        while (AnimCount > PLAYER_ANIMSPEED) {
            AnimCount = AnimCount - PLAYER_ANIMSPEED;

            AnimPhase++;

            if (AnimPhase >= FRAMES_RUN)
                AnimPhase = 0;  // Loop
        }
    }

    // Animate running, rolling and jumping
    if (Handlung == PlayerActionEnum::LAUFEN ||       // Running
            Handlung == PlayerActionEnum::RADELN ||       // Rolling
            Handlung == PlayerActionEnum::RADELN_FALL ||  // Falling while rolled up
            (Handlung == PlayerActionEnum::SPRINGEN &&    // Jumping
            yspeed > -PLAYER_MAXJUMPSPEED / 1.5f)) {
        if (InLiquid == false)
            AnimCount += Timer.sync(1.0f);  // Use different animation speeds
        else                         // on land and underwater
            AnimCount += Timer.sync(0.5f);  // Animate different speeds

        if (Handlung == PlayerActionEnum::RADELN ||
                Handlung == PlayerActionEnum::RADELN_FALL)  // As a wheel, animate faster, so
            AnimCount += Timer.sync(4.0f);                         // Just add the value again four times.

        while (AnimCount > PLAYER_ANIMSPEED) {
            AnimCount = AnimCount - PLAYER_ANIMSPEED;

            switch (Handlung)  // Animate differently depending on the action
            {
                case PlayerActionEnum::LAUFEN:  // Running animates
                {
                    AnimPhase++;

                    if (AnimPhase >= FRAMES_RUN)
                        AnimPhase = 0;  // Loop
                } break;

                case PlayerActionEnum::SPRINGEN:  // Jumping animates where first animates
                {
                    // When the player falls again
                    if (AnimPhase < FRAMES_JUMP - 1)
                        AnimPhase++;  // No loop
                } break;

                case PlayerActionEnum::RADELN:
                case PlayerActionEnum::RADELN_FALL: {
                    if (AnimPhase < PLAYERANIM_RAD_ENDE)
                        AnimPhase++;
                    else
                        AnimPhase = 0;
                } break;

                default:
                    break;
            }
        }
    }

    const auto moveVertically = [this](float distance) {
        const float target = ypos + distance;
        ypos = DoFesteAktion ? target : TileEngine.ClipVerticalMotion(ypos, target, xpos, CollideRect);
    };

    // Jumping
    if (!flying && (Handlung == PlayerActionEnum::SPRINGEN || (Handlung == PlayerActionEnum::BLITZEN && yspeed > 0.0f))) {
        // Manipulate jump speed
        if (InLiquid == false)
            yspeed += Timer.sync(JumpAdd);
        else
            yspeed += Timer.sync(JumpAdd * 2.0f / 3.0f);

        moveVertically(Timer.sync(yspeed * (InLiquid ? 2.0f / 3.0f : 1.0f)));

        if (yspeed > PLAYER_MAXJUMPSPEED)  // Fastest "fall speed" achieved?
            yspeed = PLAYER_MAXJUMPSPEED;

        if (InLiquid == false) {
            if (ypos < JumpStart - PLAYER_MAXJUMP ||  // Highest point reached? then the case
                Aktion[AKTION_JUMP] == false)         // Add to this
            {
                // The value of how fast you get back down is now calculated from the jump height, so that
                // you get back down much faster with a small jump.
                //
                JumpAdd = PLAYER_JUMPADDSPEED + abs(static_cast<int>((160.0f - (JumpySave - ypos)) / 10.0f));

                if (JumpAdd > 18.0f)
                    JumpAdd = 18.0f;
            }
        } else {
            if (ypos < JumpStart - (PLAYER_MAXJUMP + 50) ||  // Highest point in the water is different
                Aktion[AKTION_JUMP] == false)                // Add to this
                JumpAdd = PLAYER_JUMPADDSPEED;
        }
    }

    // Falling down as a wheel
    if (Handlung == PlayerActionEnum::RADELN_FALL) {
        // Manipulate jump speed
        if (InLiquid == false)
            yspeed += Timer.sync(JumpAdd);
        else
            yspeed += Timer.sync(JumpAdd * 2.0f / 3.0f);

        moveVertically(Timer.sync(yspeed * (InLiquid ? 2.0f / 3.0f : 1.0f)));

        if (yspeed > PLAYER_MAXJUMPSPEED)  // Fastest "fall speed" achieved?
            yspeed = PLAYER_MAXJUMPSPEED;

        if (bo & BLOCKWERT_WAND)  // Stuck on the ceiling?
        {
            if (yspeed < 0.0f)  // Reversal of direction
                yspeed = -yspeed / 3.0f;
            JumpAdd = PLAYER_JUMPADDSPEED;
        }
    }

    // Player "slips" away because level is sloping?
    if (!OnDrone() && (bu & BLOCKWERT_WAND || bu & BLOCKWERT_PLATTFORM))
        xspeed += Timer.sync(ScreenWinkel * 7.0f);

    // Level scroll depending on player position
    if (xspeed != 0.0f) {
        // Move only when there is no wall in the way
        const float target = xpos + Timer.sync(xspeed);
        if (DoFesteAktion || (flying && NoClip)) {
            xpos = target;
        } else if (Handlung == PlayerActionEnum::RADELN || Handlung == PlayerActionEnum::RADELN_FALL) {
            MoveWheelHorizontally(target);
        } else {
            const float start = xpos;
            xpos = TileEngine.ClipWallMotion(start, target, ypos, CollideRect, true);
            if (OnDrone() && xpos != target)
                xadd = xspeed = 0.0f;
            if (!OnDrone() && yspeed >= 0.0f && xpos != start && (bu & (BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R))) {
                float slopeY = ypos;
                if (TileEngine.BlockSlopes(xpos, slopeY, CollideRect, 0.0f) &&
                    std::abs(slopeY - ypos) <= std::abs(xpos - start) + 2.0f) {
                    if (!TileEngine.OverlapsSolidWall(xpos, slopeY, CollideRect))
                        ypos = slopeY;
                    else if (slopeY < ypos)
                        xpos = start;
                }
            }
        }

        // Clamp after movement too, so a solo player cannot overshoot a
        // locked widescreen edge between animation and rendering.
        const bool wideArena = TileEngine.HasWideBossArena();
        if (!StageClearRunning && (wideArena || (NUMPLAYERS == 2 && !TileEngine.HasFreeCoopCamera()))) {
            const bool wide = wideArena || TileEngine.LevelSplitScreenType() == SplitScreenType::OneScreen;
            const auto bounds = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, wide);
            xpos = std::clamp(xpos, bounds.left, bounds.right - PLAYER_FRAME_WIDTH);
        }
    }

    /*if (Handlung != PlayerActionEnum::SPRINGEN	&&
        Handlung != PlayerActionEnum::RADELN_FALL &&
        yspeed <= 0.0f)
        TileEngine.YOffset -= Timer.sync(PLAYER_MAXJUMPSPEED);*/

    if (NUMPLAYERS == 1 && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        if (xpos - TileEngine.XOffset < 20.0f)
            TileEngine.XOffset = xpos - 20.0f;
        if (xpos - TileEngine.XOffset > 550.0f)
            TileEngine.XOffset = xpos - 550.0f;
    }

    // DKS - By using a bounds-checked array for itsPreCalcedRects[] when debugging,
    //      I found AnimPhase was going out of bounds of the number of frames when
    //      Handlung==PlayerActionEnum::LAUFEN (running), at times. So, I've added some checks here
    //      to ensure that never happens:
    switch (Handlung) {
        case PlayerActionEnum::RADELN:
        case PlayerActionEnum::RADELN_FALL:
            if (AnimPhase >= 8)
                AnimPhase = 0;
            break;
        case PlayerActionEnum::LAUFEN:
            // DKS - This was the problematic one causing out-of-bounds access to itsPreCalcedRects
            if (AnimPhase >= FRAMES_RUN)
                AnimPhase = 0;
            break;
        case PlayerActionEnum::BLITZEN:
        case PlayerActionEnum::BEAMLADEN:
            if (AnimPhase >= 36)
                AnimPhase = 0;
            break;
        case PlayerActionEnum::DREHEN:
            if (AnimPhase >= 20)
                AnimPhase = 0;
            break;
        case PlayerActionEnum::SPRINGEN:
            if (AnimPhase >= 12)
                AnimPhase = 0;
            break;
        case PlayerActionEnum::PISSEN:
            if (AnimPhase >= 18)
                AnimPhase = 0;
            break;
        default:
            break;
    }
}

// --------------------------------------------------------------------------------------
// Actions when the player is on a platform
// --------------------------------------------------------------------------------------

void PlayerClass::CarryPlatform(float distance, float targetY) {
    xpos = TileEngine.ClipWallMotion(xpos, xpos + distance, ypos, CollideRect, true);
    const float safeY = TileEngine.ClipVerticalMotion(ypos, targetY, xpos, CollideRect);
    if (!TileEngine.OverlapsSolidWall(xpos, safeY, CollideRect))
        ypos = safeY;
    if (std::abs(ypos - targetY) > 0.001f)
        AufPlattform = nullptr;
}

void PlayerClass::DoPlattformStuff() {
    if (AufPlattform == nullptr)
        return;

    if (AufPlattform->GegnerArt == REITFLUGSACK)
        return;

    if (Handlung == PlayerActionEnum::SPRINGEN) {
        Handlung = PlayerActionEnum::STEHEN;
        yspeed = 0.0f;
    }

    if (Aktion[AKTION_JUMP] == false)
        JumpPossible = true;

    // Elevator driven over the ground? Then the player gets stuck on it
    if (bu & BLOCKWERT_WAND || bu & BLOCKWERT_PLATTFORM) {
        AufPlattform = nullptr;
    } else {
        const bool movingLift = AufPlattform->GegnerArt == FAHRSTUHL && g_Fahrstuhl_yPos >= 0.0f;
        const float platformY = movingLift ? g_Fahrstuhl_yPos : AufPlattform->yPos;
        CarryPlatform(0.0f, platformY + GegnerRect[AufPlattform->GegnerArt].top - CollideRect.bottom);
    }
}

namespace {
// Damage is sampled in 32px boxes. Using those same boxes for light leaves
// the flash buried in a wall, or stops it short when a corner grazes the box.
// Follow the beam centre to the first surface, including partial slope tiles.
float LightReach(glm::vec2 origin, glm::vec2 direction, float range) {
    for (float distance = 0; distance < range; distance += 0.5f) {
        const auto point = origin + direction * distance;
        if (point.x < 0 || point.y < 0 || point.x >= TileEngine.LEVELSIZE_X * TILESIZE_X ||
            point.y >= TileEngine.LEVELSIZE_Y * TILESIZE_Y)
            return distance;

        const int col = static_cast<int>(point.x) / TILESIZE_X;
        const int row = static_cast<int>(point.y) / TILESIZE_Y;
        const auto block = TileEngine.TileAt(col, row).Block;
        const float x = point.x - col * TILESIZE_X;
        const float y = point.y - row * TILESIZE_Y;
        if (block & BLOCKWERT_SCHRAEGE_L) {
            if (y >= x)
                return distance;
        } else if (block & BLOCKWERT_SCHRAEGE_R) {
            if (y >= TILESIZE_X - x)
                return distance;
        } else if (block & BLOCKWERT_WAND) {
            return distance;
        }
    }
    return range;
}
}  // namespace

// --------------------------------------------------------------------------------------
// Draw players at the current position, depending on condition
//
//	Light : Player additive render color : render with color "CurrentColor"
// --------------------------------------------------------------------------------------

bool PlayerClass::DrawPlayer(bool leuchten, bool farbe, bool advanceEffects) {
    if (Energy <= 0.0f && Handlung == PlayerActionEnum::TOT)
        return false;

    if (leuchten)
        DirectGraphics.SetAdditiveMode();

    const float xdraw = xpos - TileEngine.XOffset;
    float ydraw = ypos - TileEngine.YOffset;

    // In the water? Then let it swim.
    // DKS - This original block of code never had an effect because there are no platforms
    //      So, when I had it also execute when standing on
    //      a BLOCKWERT_WAND tile, I discovered the left/right swaying was very ugly
    //      and not even in coordination with other artwork lying in water. I've disabled
    //      it entirely:
#if 0
    if (InLiquid == true &&
            bo & BLOCKWERT_LIQUID &&
            bu & BLOCKWERT_PLATTFORM)
    {
        int yLevel = static_cast<int>(ypos + 80.0f) / 20;
        int off = static_cast<int>(TileEngine.SinPos2 + yLevel) % 40;

        xdraw -= TileEngine.SinList2[off];
    }
#endif  // 0

    // Damaged? Then let players blink
    if (advanceEffects) {
        DamageCounter = DamageCounter > 0.0f ? DamageCounter - Timer.sync(5.0f) : 0.0f;
        if (DamageCounter == 0.0f)
            SoundManager.StopWave(SOUND::ABZUG + SoundOff);
    }

    D3DCOLOR Color = TileEngine.LightValue(xpos, ypos, CollideRect, false);

    if (Handlung == PlayerActionEnum::BLITZEN)
        Color = Color | 0xFF0000FF;

    if (ShotDelay > 1.0f)
        Color = 0xFFFFFFFF;

    // Player does not render normally (e.g. when he flashes after collecting weapons)
    // Then set the appropriate color.
    if (farbe)
        Color = CurrentColor;

    //	if (this == Player[1])
    //		Color = 0xFFBBFFBB;

    bool blick = (Blickrichtung == DirectionEnum::RECHTS);

    //---- - Show players
    switch (Handlung) {
            // Player spins (or falls) as a wheel through the area
        case PlayerActionEnum::RADELN:
        case PlayerActionEnum::RADELN_FALL: {
            PlayerRad.RenderSprite(xdraw + 17, ydraw + 45, AnimPhase, Color, blick);
        } break;

            // Player stands and does nothing
        case PlayerActionEnum::STEHEN: {
            if (Aktion[AKTION_UNTEN] && !Aktion[AKTION_SHOOT] && !Aktion[AKTION_GRANATE])
                PlayerKucken.RenderSprite(xdraw, ydraw, 1, Color, !blick);
            else {
                if (AnimPhase < FRAMES_IDLE * 3) {
                    int a = AnimPhase % FRAMES_IDLE;

                    if (ShotDelay > 0.25f && FlameThrower == false)
                        PlayerIdle.RenderSprite(xdraw, ydraw, FRAMES_IDLE, Color, !blick);
                    else
                        PlayerIdle.RenderSprite(xdraw, ydraw, a, Color, !blick);
                } else {
                    int a = AnimPhase - FRAMES_IDLE * 3;
                    PlayerIdle2.RenderSprite(xdraw, ydraw, a, Color, !blick);
                }
            }

        } break;

            // Player Aims Up
        case PlayerActionEnum::SCHIESSEN_O: {
            if (Aktion[AKTION_SHOOT] || Aktion[AKTION_GRANATE]) {
                if (ShotDelay > 0.25f && FlameThrower == false)
                    PlayerOben.RenderSprite(xdraw, ydraw, 1, Color, !blick);
                else
                    PlayerOben.RenderSprite(xdraw, ydraw, 0, Color, !blick);
            } else
                PlayerKucken.RenderSprite(xdraw, ydraw, 0, Color, !blick);
        } break;

            // Player Aims to the Left or Right Top
        case PlayerActionEnum::SCHIESSEN_LO:
        case PlayerActionEnum::SCHIESSEN_RO: {
            // Shooting while standing?
            if (WalkLock == true) {
                if (ShotDelay > 0.25f && FlameThrower == false)
                    PlayerDiagonal.RenderSprite(xdraw, ydraw, 1, Color, !blick);
                else
                    PlayerDiagonal.RenderSprite(xdraw, ydraw, 0, Color, !blick);
            }

            /*
                        // Or running?
                        else
                        {
                            if (ShotDelay > 0.25f)
                                PlayerRunDiagonal[AnimPhase].RenderSprite(xdraw, ydraw, 0, Color, !blick);
                            else
                                PlayerRunDiagonal[AnimPhase].RenderSprite(xdraw, ydraw, 0, Color, !blick);
                        }
            */
        } break;

        // Player Aims to the Left or Bottom Right
        /*		case SCHIESSEN_LU:
                case SCHIESSEN_RU:
                {
                    PlayerBlitz.RenderSprite(xdraw, ydraw, 4, Color, blick);
                } break;*/

        // DKS - This "surfing" appears never to have been implemented (no image for it) so disabled it:
#if 0
// Player surfing
    case PlayerActionEnum::SURFEN :
    {
        PlayerSurf.RenderSprite(xdraw, ydraw, 0, Color, false);
    }
    break;

// Player Jumps at Surf
    case PlayerActionEnum::SURFENJUMP :
    {
        PlayerSurf.RenderSprite(xdraw, ydraw, 0, Color, false);
    }
    break;

// Player surfing in the Kien
    case PlayerActionEnum::SURFENCROUCH :
    {
        PlayerSurf.RenderSprite(xdraw, ydraw, 1, Color, false);
    }
    break;
#endif  // 0

            // The player jumps
        case PlayerActionEnum::SPRINGEN: {
            if (AimingUp()) {
                if (DiagonalAim())
                    PlayerJumpDiagonal.RenderSprite(xdraw, ydraw, AnimPhase, Color, !blick);
                else
                    PlayerJumpUp.RenderSprite(xdraw, ydraw, AnimPhase, Color, !blick);
            } else
                PlayerJump.RenderSprite(xdraw, ydraw, AnimPhase, Color, !blick);

        } break;

            // Players are running
        case PlayerActionEnum::LAUFEN: {
            PlayerRun.RenderSprite(xdraw, ydraw, AnimPhase, Color, !blick);
        } break;

            // Does the player have to pull brutally?
        case PlayerActionEnum::PISSEN: {
            PlayerPiss.RenderSprite(xdraw, ydraw, AnimPhase, Color, !blick);
        } break;

            // Player shoots lightning or loads the beam
        case PlayerActionEnum::BLITZEN:
        case PlayerActionEnum::BEAMLADEN: {
            PlayerBlitz.RenderSprite(xdraw, ydraw, AnimPhase, Color, !blick);
        } break;

            // The player is ducking
        case PlayerActionEnum::DUCKEN: {
            if (ShotDelay > 0.25f)
                PlayerCrouch.RenderSprite(xdraw, ydraw, 1, Color, !blick);
            else
                PlayerCrouch.RenderSprite(xdraw, ydraw, 0, Color, !blick);
        } break;

            // Player rides on the flight drone
        case PlayerActionEnum::SACKREITEN: {
            if (Blickrichtung == DirectionEnum::LINKS)
                PlayerRide.RenderSprite(xdraw, ydraw, 0, Color);
            else if (Blickrichtung == DirectionEnum::RECHTS)
                PlayerRide.RenderSprite(xdraw, ydraw, 10, Color);
        } break;

        case PlayerActionEnum::DREHEN: {
            PlayerRide.RenderSprite(xdraw, ydraw, AnimPhase, Color);
        } break;

        default:
            break;
    }

    // Keep both parts of the flash together at the first surface. Work in
    // world space so different cameras see the same source at a wall.
    if (FlameTime > 0.0f && !leuchten && !farbe && !AlreadyDrawn) {
        const auto spriteOffset = CalcAustrittsPunkt();
        const glm::vec2 origin(xpos + 35, ypos + (Handlung == PlayerActionEnum::DUCKEN ? 58 : 35));
        const glm::vec2 muzzle(xpos + AustrittX, ypos + AustrittY);
        const float distance = glm::length(muzzle - origin);
        glm::vec2 position(xdraw, ydraw);
        if (distance > 0.0f) {
            const auto direction = (muzzle - origin) / distance;
            position += direction * (LightReach(origin, direction, distance) - distance);
        }

        if (AustrittAnim >= 0 && AustrittAnim < 3) {
            const int frame = FlameAnim + (FlameThrower ? 1 : SelectedWeapon) * 2;
            auto &flash = Projectiles.QueueLight(Projectiles.SchussFlamme[AustrittAnim],
                position.x + spriteOffset.x, position.y + spriteOffset.y, 0xFFFFFFFF, 0, frame);
            flash.mirrored = Blickrichtung == DirectionEnum::LINKS;
        }
        if (options_Detail >= DETAIL_MEDIUM) {
            const int color = FlameThrower ? 0 : SelectedWeapon;
            constexpr uint32_t colors[] = {0x88FFCC99, 0x8899CCFF, 0x8899FFCC};
            if (color >= 0 && color < 3)
                Projectiles.QueueLight(Projectiles.SchussFlammeFlare, position.x + AustrittX - 70.0f,
                                       position.y + AustrittY - 70.0f, colors[color]);
        }
    }

    // Display flash or charge beam
    //
    if (Handlung == PlayerActionEnum::BLITZEN && AlreadyDrawn == false)
        DoLightning(advanceEffects);

    if (Handlung == PlayerActionEnum::BEAMLADEN && AlreadyDrawn == false)
        LoadBeam(advanceEffects);

    if (leuchten)
        DirectGraphics.SetColorKeyMode();

    // Sparks and so stuff when the player is wounded
    //
    if (advanceEffects && !Console.Showing)
        DoStuffWhenDamaged();

    PartikelSystem.ResetPartikelTexture();

    AlreadyDrawn = true;

    return true;
}

void PlayerClass::FinishDrawingFrame() {
    if (FlameTime > 0.0f)
        FlameTime -= Timer.getSpeedFactor();
    if (BlinkCounter > 0.0f)
        BlinkCounter -= Timer.sync(0.5f);
}

// --------------------------------------------------------------------------------------
// Move players with current speed
// --------------------------------------------------------------------------------------

void PlayerClass::SeparateCoopSpawn(const PlayerClass &partner) {
    if (!CoopPlayerReady(partner))
        return;
    const auto overlapsPartner = [&](float x) {
        return x + CollideRect.left < partner.xpos + partner.CollideRect.right + 4 &&
               x + CollideRect.right > partner.xpos + partner.CollideRect.left - 4 &&
               ypos + CollideRect.top < partner.ypos + partner.CollideRect.bottom &&
               ypos + CollideRect.bottom > partner.ypos + partner.CollideRect.top;
    };
    if (!overlapsPartner(xpos))
        return;

    // Prefer a supported spot on the same ledge. Airborne starts can use open air.
    float fallback = xpos;
    const int preferredSide = PlayerNumber == 0 ? -1 : 1;
    for (int distance = 2 * TILESIZE_X; distance <= 6 * TILESIZE_X; distance += TILESIZE_X / 2) {
        for (int side : {preferredSide, -preferredSide}) {
            const float x = xpos + side * distance;
            if (x < 0 || x + PLAYER_FRAME_WIDTH > TileEngine.LEVELPIXELSIZE_X || overlapsPartner(x) ||
                TileEngine.OverlapsSolidWall(x, ypos, CollideRect) ||
                TileEngine.ClipWallMotion(xpos, x, ypos, CollideRect, true) != x)
                continue;
            if (TileEngine.ClipVerticalMotion(ypos, ypos + TILESIZE_Y, x, CollideRect) < ypos + TILESIZE_Y) {
                xpos = x;
                return;
            }
            if (fallback == xpos)
                fallback = x;
        }
    }
    xpos = fallback;
}

void PlayerClass::MovePlayer() {
    // If the player just leaves the level remotely, then right away
    if (DoFesteAktion == true || Handlung == PlayerActionEnum::TOT)
        return;

    // Check out the left edges
    if (xpos < 0.0f)
        xpos = 0.0f;

    // Out on the right
    if (xpos > TileEngine.LEVELPIXELSIZE_X - 80.0f)
        xpos = TileEngine.LEVELPIXELSIZE_X - 80.0f;

    // Out of the bottom
    if (ypos > TileEngine.LEVELPIXELSIZE_Y) {
        if (IsInvulnerable()) {
            xpos = xposold = JumpxSave;
            ypos = yposold = JumpySave;
            yspeed = 0.0f;
            JumpAdd = PLAYER_JUMPADDSPEED;
        } else {
            Energy = 0.0f;
        }
    }

    // A scripted sequence can force the Dynamic camera back to one view.
    if (TileEngine.LevelSplitScreenType() == SplitScreenType::Dynamic && CoopNeedsPartner() &&
        !TileEngine.HasFreeCoopCamera()) {
        const auto &partner = Player[1 - PlayerNumber];
        if (CoopPlayerReady(partner) && ypos > partner.ypos + RENDERHEIGHT) {
            xpos = partner.xpos;
            ypos = partner.ypos;
            SeparateCoopSpawn(partner);
            xposold = xpos;
            yposold = ypos;
            yspeed = 0.0f;
        }
    }

    // to the ceiling
    if (ypos < 0.0f) {
        if (yspeed < 0.0f)
            yspeed = -yspeed * 2 / 3;
        else
            ypos = 0.0f;
    }

    // Check the edges for curly screen
    if (TileEngine.Zustand != TileStateEnum::SCROLLBAR) {
        const bool oneScreen = NUMPLAYERS == 2 && TileEngine.LevelSplitScreenType() == SplitScreenType::OneScreen;
        const bool wide = oneScreen || TileEngine.HasWideBossArena();
        const auto bounds = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, wide);
        const float rightInset = wide ? PLAYER_FRAME_WIDTH : 60.0f;
        xpos = std::clamp(xpos, bounds.left, bounds.right - rightInset);

        // In the elevator level?
        //
        if (g_Fahrstuhl_yPos > -1.0f) {
            // Yes, then check if players are outside the screen, and if yes, we just let him die like that.
            //
            if (ypos + CollideRect.bottom < TileEngine.YOffset || ypos > TileEngine.YOffset + RENDERHEIGHT) {
                if (IsInvulnerable()) {
                    xpos = xposold = TileEngine.XOffset + 320.0f - 35.0f;
                    ypos = yposold = g_Fahrstuhl_yPos - CollideRect.bottom - 1;
                    yspeed = 0.0f;
                } else {
                    Energy = 0.0f;
                }
            }
        } else {
            if (ypos < TileEngine.YOffset)
                ypos = TileEngine.YOffset;
        }
    }
}

void PlayerClass::GiveShield() {
    if (Shield <= 0.0f) {
        Projectiles.PushProjectile(xpos, ypos, SHIELDSPAWNER, this);
        Projectiles.PushProjectile(xpos, ypos, SHIELDSPAWNER2, this);
    }
    Shield = 100.0f;
}

void PlayerClass::UsePowerline() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::POWERLINE);
    PowerLinePossible = false;
    --PowerLines;

    const float top = TileEngine.IsCoopSplit() ? std::max(0.0f, ypos + 40.0f - RENDERHEIGHT / 2)
                                               : TileEngine.YOffset;
    const int firstRow = static_cast<int>(top) / TILESIZE_Y - 1;
    for (int row = firstRow; row < firstRow + RENDERHEIGHT / TILESIZE_Y + 2; ++row) {
        const float y = static_cast<float>(row * TILESIZE_Y);
        Projectiles.PushProjectile(xpos + 20.0f, y, POWERLINE, this);
        Projectiles.PushProjectile(xpos + 20.0f, y, POWERLINE2, this);
    }
}

// --------------------------------------------------------------------------------------
// Player shoots with primary weapon
// --------------------------------------------------------------------------------------

void PlayerClass::PlayerShoot() {
    float wadd = 0.0f;
    int yoff;

    CalcAustrittsPunkt();

    //----- Y offset of the cartridge case

    // DKS - This appears never to have been implemented (no image for it) so disabled it:
#if 0
    // Surfing
    if (Handlung == PlayerActionEnum::SURFEN ||
            Handlung == PlayerActionEnum::SURFENJUMP)
        yoff = -13;
    else if (Handlung == PlayerActionEnum::SURFENCROUCH)
        yoff = -1;

    // Other action
    else
#endif  // 0
    {
        if (Handlung == PlayerActionEnum::DUCKEN)
            yoff = 23;
        else
            yoff = 0;
    }

    //------ Determine the direction of the projectile

    // Hurrican is aiming up
    //
    if (Handlung == PlayerActionEnum::SCHIESSEN_O ||
        (Handlung == PlayerActionEnum::SPRINGEN && Aktion[AKTION_OBEN] && !DiagonalAim())) {
        if (Blickrichtung == DirectionEnum::LINKS)
            wadd = 90.0f;
        else
            wadd = -90.0f;
    } else

        // Hurrican aims at the top left
        //
        if (Handlung == PlayerActionEnum::SCHIESSEN_LO ||
            (Handlung == PlayerActionEnum::SPRINGEN && DiagonalAim() < 0))
        wadd = 45.0f;
    else

        // Hurrican is aiming for the top right
        //
        if (Handlung == PlayerActionEnum::SCHIESSEN_RO ||
            (Handlung == PlayerActionEnum::SPRINGEN && DiagonalAim() > 0))
        wadd = -45.0f;

    if (Handlung != PlayerActionEnum::RADELN &&  // Normal shooting?
        Handlung != PlayerActionEnum::RADELN_FALL) {
        float tempadd = 0.0f;
        int tempshot = 0;

        if (FlameThrower) {
            WinkelUebergabe = 90.0f + wadd;
            Projectiles.PushProjectile(xpos - tempadd + AustrittX - 29.0f, ypos - tempadd + AustrittY - 33.0f, PLAYERFIRE,
                                       this);
            ShotDelay = PLAYER_SHOTDELAY / 5.0f;

            // DKS - Added function WaveIsPlaying() to SoundManagerClass:
            if (!SoundManager.WaveIsPlaying(SOUND::FLAMETHROWER + SoundOff))
                SoundManager.PlayWave(100, 128, 11025, SOUND::FLAMETHROWER + SoundOff);
        } else
            switch (SelectedWeapon) {
                    //----- Spread Shot

                case 0: {
                    // Normal shots
                    //
                    if (RiesenShotExtra <= 0.0f) {
                        tempadd = 8.0f;
                        tempshot = SPREADSHOT;
                        SoundManager.PlayWave(100, 128, 11025, SOUND::SPREADSHOT);
                    } else {
                        tempadd = 16.0f;
                        tempshot = SPREADSHOTBIG;
                        SoundManager.PlayWave(100, 128, 8000, SOUND::SPREADSHOT);
                    }

                    WinkelUebergabe = 90.0f + wadd;

                    if (CurrentWeaponLevel[SelectedWeapon] < 5)
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);

                    if (CurrentWeaponLevel[SelectedWeapon] >= 5)
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);

                    if (CurrentWeaponLevel[SelectedWeapon] > 1 && CurrentWeaponLevel[SelectedWeapon] < 6) {
                        WinkelUebergabe = 82.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);

                        WinkelUebergabe = 98.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] >= 6) {
                        WinkelUebergabe = 82.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);

                        WinkelUebergabe = 98.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] > 2 && CurrentWeaponLevel[SelectedWeapon] < 7) {
                        WinkelUebergabe = 74.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);

                        WinkelUebergabe = 106.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] >= 7) {
                        WinkelUebergabe = 74.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);

                        WinkelUebergabe = 106.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] > 3 && CurrentWeaponLevel[SelectedWeapon] < 8) {
                        WinkelUebergabe = 66.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);

                        WinkelUebergabe = 114.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot,
                                                   this);
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] >= 8) {
                        WinkelUebergabe = 66.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);

                        WinkelUebergabe = 114.0f + wadd;
                        Projectiles.PushProjectile(xpos - tempadd + AustrittX, ypos - tempadd + AustrittY, tempshot + 1,
                                                   this);
                    }
                } break;

                    //----- LaserShot

                case 1: {
                    float tempaddx, tempaddy;
                    float mul1 = 7.0f / 8.0f;

                    // Normal shots
                    //
                    if (RiesenShotExtra <= 0.0f) {
                        tempaddx = 8.0f;
                        tempaddy = 24.0f;
                        tempshot = LASERSHOT;
                        SoundManager.PlayWave(100, 128, 11025, SOUND::LASERSHOT);
                    } else {
                        tempaddx = 12.0f;
                        tempaddy = 40.0f;
                        tempshot = LASERSHOTBIG;
                        SoundManager.PlayWave(100, 128, 8000, SOUND::LASERSHOT);
                    }

                    WinkelUebergabe = 90.0f + wadd;

                    if (CurrentWeaponLevel[SelectedWeapon] == 4 || CurrentWeaponLevel[SelectedWeapon] == 6)
                        Projectiles.PushProjectile(xpos - tempaddx + AustrittX - 4.0f, ypos - tempaddy + AustrittY,
                                                   tempshot + 1, this);

                    if (CurrentWeaponLevel[SelectedWeapon] == 1 || CurrentWeaponLevel[SelectedWeapon] == 3 ||
                        CurrentWeaponLevel[SelectedWeapon] == 5)
                        Projectiles.PushProjectile(xpos - tempaddx + AustrittX, ypos - tempaddy + AustrittY, tempshot,
                                                   this);

                    if (CurrentWeaponLevel[SelectedWeapon] == 2) {
                        if (wadd == 0.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1, tempshot, this);
                        }

                        if (wadd == 45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddx * mul1 + AustrittX - 2.0f,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddx * mul1 + AustrittX + 2.0f,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1, tempshot, this);
                        }

                        if (wadd == -45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddx * mul1 + AustrittX + 6.0f,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddx * mul1 + AustrittX + 2.0f,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1, tempshot, this);
                        }

                        if (wadd == 90.0f || wadd == -90.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * mul1,
                                                       ypos - tempaddy + AustrittY, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX + tempaddx * mul1,
                                                       ypos - tempaddy + AustrittY, tempshot, this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] >= 7) {
                        if (wadd == 0.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1, tempshot + 1,
                                                       this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1, tempshot + 1,
                                                       this);
                        }

                        if (wadd == 45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddx * mul1 * 0.75f + AustrittX,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1 * 0.75f,
                                                       tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddx * mul1 * 0.75f + AustrittX,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1 * 0.75f,
                                                       tempshot + 1, this);
                        }

                        if (wadd == -45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddx * mul1 * 0.75f + AustrittX,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1 * 0.75f,
                                                       tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddx * mul1 * 0.75f + AustrittX,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1 * 0.75f,
                                                       tempshot + 1, this);
                        }

                        if (wadd == 90.0f || wadd == -90.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * mul1,
                                                       ypos - tempaddy + AustrittY, tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX + tempaddx * mul1,
                                                       ypos - tempaddy + AustrittY, tempshot + 1, this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] >= 3 && CurrentWeaponLevel[SelectedWeapon] <= 4) {
                        if (wadd == 0.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung),
                                                       ypos - tempaddy - tempaddx * mul1 * 2.3f + AustrittY, tempshot,
                                                       this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung),
                                                       ypos - tempaddy + tempaddx * mul1 * 2.3f + AustrittY, tempshot,
                                                       this);
                        }

                        if (wadd == 90.0f || wadd == -90.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddx * mul1 * 2.3f + AustrittX,
                                                       ypos - tempaddy / 2 + AustrittY, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddx * mul1 * 2.3f + AustrittX,
                                                       ypos - tempaddy / 2 + AustrittY, tempshot, this);
                        }

                        if (wadd == 45.0f) {
                            Projectiles.PushProjectile(xpos + tempaddx * mul1 * 2.3f + AustrittX,
                                                       ypos - tempaddy + AustrittY, tempshot, this);
                            Projectiles.PushProjectile(xpos + tempaddx - tempaddx * mul1 * 2.3f + AustrittX,
                                                       ypos - tempaddy + tempaddx * 3 + AustrittY, tempshot, this);
                        }

                        if (wadd == -45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx * mul1 * 4 + AustrittX,
                                                       ypos - tempaddy + AustrittY, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx * 2 + tempaddx * mul1 * 2.3f + AustrittX,
                                                       ypos - tempaddy + tempaddx * 2 + AustrittY, tempshot, this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] == 5 || CurrentWeaponLevel[SelectedWeapon] == 6) {
                        if (wadd == 0.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung) * 2,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1 * 2, tempshot + 1,
                                                       this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung) * 2,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1 * 2, tempshot + 1,
                                                       this);
                        }

                        if (wadd == 90.0f || wadd == -90.0f) {
                            Projectiles.PushProjectile(xpos + tempaddx * mul1 * 2 - tempaddx + AustrittX - 4,
                                                       ypos - tempaddy + AustrittY + tempaddx, tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx * mul1 * 2 - tempaddx + AustrittX - 4,
                                                       ypos - tempaddy + AustrittY + tempaddx, tempshot + 1, this);
                        }

                        if (wadd == 45.0f) {
                            Projectiles.PushProjectile(xpos + tempaddx + AustrittX - 4, ypos - tempaddy + AustrittY,
                                                       tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - 4,
                                                       ypos - tempaddy + tempaddx * 2 + AustrittY, tempshot + 1, this);
                        }

                        if (wadd == -45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx * 3 + AustrittX - 6, ypos - tempaddy + AustrittY,
                                                       tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - 4,
                                                       ypos - tempaddy + tempaddx * 2 + AustrittY, tempshot + 1, this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] == 7) {
                        if (wadd == 0.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung) * 2,
                                                       ypos - tempaddy + AustrittY - tempaddx * mul1 * 3, tempshot,
                                                       this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung) * 2,
                                                       ypos - tempaddy + AustrittY + tempaddx * mul1 * 3, tempshot,
                                                       this);
                        }

                        if (wadd == 45.0f) {
                            Projectiles.PushProjectile(xpos + tempaddx * 2 + AustrittX + 6, ypos - tempaddy + AustrittY,
                                                       tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx * 2 + AustrittX + 4,
                                                       ypos - tempaddy + tempaddx * 5 / 2 + AustrittY, tempshot, this);
                        }

                        if (wadd == -45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx * 4 + AustrittX + 2, ypos - tempaddy + AustrittY,
                                                       tempshot, this);
                            Projectiles.PushProjectile(xpos + AustrittX + 4,
                                                       ypos - tempaddy + tempaddx * 5 / 2 + AustrittY, tempshot, this);
                        }

                        if (wadd == 90.0f || wadd == -90.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddy * mul1 + AustrittX + 3,
                                                       ypos - tempaddy / 2 + AustrittY, tempshot, this);
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddy * mul1 + AustrittX + 4,
                                                       ypos - tempaddy / 2 + AustrittY, tempshot, this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] == 8) {
                        if (wadd == 0.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung) * 2,
                                                       ypos - tempaddy + AustrittY - tempaddx * 3, tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx + AustrittX - tempaddx * Direction::asInt(Blickrichtung) * 2,
                                                       ypos - tempaddy + AustrittY + tempaddx * 3, tempshot + 1, this);
                        }

                        if (wadd == 45.0f) {
                            Projectiles.PushProjectile(xpos + tempaddx * 3 + AustrittX, ypos - tempaddy + AustrittY,
                                                       tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx * 2 + AustrittX,
                                                       ypos - tempaddy + tempaddx * 3 + AustrittY, tempshot + 1, this);
                        }

                        if (wadd == -45.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx * 4.5f + AustrittX, ypos - tempaddy + AustrittY,
                                                       tempshot + 1, this);
                            Projectiles.PushProjectile(xpos + AustrittX, ypos - tempaddy + tempaddx * 3 + AustrittY,
                                                       tempshot + 1, this);
                        }

                        if (wadd == 90.0f || wadd == -90.0f) {
                            Projectiles.PushProjectile(xpos - tempaddx - tempaddy * mul1 + AustrittX,
                                                       ypos - tempaddy / 2 + AustrittY, tempshot + 1, this);
                            Projectiles.PushProjectile(xpos - tempaddx + tempaddy * mul1 + AustrittX,
                                                       ypos - tempaddy / 2 + AustrittY, tempshot + 1, this);
                        }
                    }

                } break;

                    //----- BounceShot

                case 2: {
                    float tempadd2;

                    // Normal shots
                    //
                    if (RiesenShotExtra <= 0.0f) {
                        tempadd2 = 12.0f;
                        tempshot = BOUNCESHOT1;

                        SoundManager.PlayWave(100, 128, 11025, SOUND::BOUNCESHOT);
                    } else {
                        tempadd2 = 24.0f;
                        tempshot = BOUNCESHOTBIG1;
                        SoundManager.PlayWave(100, 128, 8000, SOUND::BOUNCESHOT);
                    }

                    WinkelUebergabe = 90.0f + wadd;

                    // if (CurrentWeaponLevel[SelectedWeapon] <= 5)
                    Projectiles.PushProjectile(xpos - tempadd2 + AustrittX, ypos - tempadd2 + AustrittY, tempshot, this);

                    /*
                    if (CurrentWeaponLevel[SelectedWeapon] == 5)
                    {
                        if (wadd == 0.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX + 4, ypos-tempadd2+AustrittY-11,
                    tempshot+1, this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX + 4, ypos-tempadd2+AustrittY+19,
                    tempshot+1, this);
                        }
                        else
                        if (wadd ==  90.0f ||
                            wadd == -90.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX-11, ypos-tempadd2+AustrittY+4, tempshot+1,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX+19, ypos-tempadd2+AustrittY+4, tempshot+1,
                    this);
                        }
                        else
                        if (wadd == 45.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX-7, ypos-tempadd2+AustrittY+17, tempshot+1,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX+17, ypos-tempadd2+AustrittY-7, tempshot+1,
                    this);
                        }
                        else
                        if (wadd == -45.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX-7, ypos-tempadd2+AustrittY-7, tempshot+1,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX+17, ypos-tempadd2+AustrittY+15, tempshot+1,
                    this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] > 5)
                    {
                        if (wadd ==  0.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX, ypos-tempadd2+AustrittY-10, tempshot,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX, ypos-tempadd2+AustrittY+10, tempshot,
                    this);
                        }
                        else
                        if (wadd ==  90.0f ||
                            wadd == -90.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX-10, ypos-tempadd2+AustrittY, tempshot,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX+10, ypos-tempadd2+AustrittY, tempshot,
                    this);
                        }

                        if (wadd == -45.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX-7, ypos-tempadd2+AustrittY-7, tempshot,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX+7, ypos-tempadd2+AustrittY+7, tempshot,
                    this);
                        }
                        else
                        if (wadd == 45.0f)
                        {
                            Projectiles.PushProjectile(xpos-tempadd2+AustrittX+7, ypos-tempadd2+AustrittY-7, tempshot,
                    this); Projectiles.PushProjectile(xpos-tempadd2+AustrittX-7, ypos-tempadd2+AustrittY+7, tempshot,
                    this);
                        }
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] == 7)
                    {
                        WinkelUebergabe = 60.0f + wadd;
                        Projectiles.PushProjectile(xpos-tempadd2+AustrittX, ypos-tempadd2+AustrittY, tempshot+2, this);

                        WinkelUebergabe = 120.0f + wadd;
                        Projectiles.PushProjectile(xpos-tempadd2+AustrittX, ypos-tempadd2+AustrittY, tempshot+2, this);
                    }

                    if (CurrentWeaponLevel[SelectedWeapon] == 8)
                    {
                        WinkelUebergabe = 60.0f + wadd;
                        Projectiles.PushProjectile(xpos-tempadd2+AustrittX, ypos-tempadd2+AustrittY, tempshot+1, this);

                        WinkelUebergabe = 120.0f + wadd;
                        Projectiles.PushProjectile(xpos-tempadd2+AustrittX, ypos-tempadd2+AustrittY, tempshot+1, this);
                    }
                    */

                } break;

                default:
                    break;
            }  // switch

        if (!FlameThrower) {
            // Eject cartridge case on SpreadShot
            if (SelectedWeapon == 0)
                PartikelSystem.PushPartikel(xpos + 30.0f, ypos + 24.0f + yoff, BULLET, this);
            else

                // Smoke cloud in lasers
                if (SelectedWeapon == 1)
                PartikelSystem.PushPartikel(xpos + 30.0f, ypos + 24.0f + yoff, SMOKE3);
            else

                // Green sparks at the bounce
                if (SelectedWeapon == 2)
                for (int i = 0; i < 2; i++)
                    PartikelSystem.PushPartikel(xpos + 30.0f + static_cast<float>(GetRandom(4)),
                                                ypos + 28.0f + yoff + static_cast<float>(GetRandom(4)), FUNKE2);
        }

        // Projectile flame
        FlameTime = 1.0f;
        FlameAnim = GetRandom(2);
    }

    else  // or put on a bomb
    {
        // A huge bomb?
        if (RiesenShotExtra > 0.0f)
            Projectiles.PushProjectile(xpos + 26.0f, ypos + 46.0f, BOMBEBIG, this);

        // Or normal
        else
            Projectiles.PushProjectile(xpos + 30.0f, ypos + 56.0f, BOMBE, this);
    }
}

// --------------------------------------------------------------------------------------
// Player grenades
// --------------------------------------------------------------------------------------

void PlayerClass::PlayerGrenadeShoot() {
    CalcAustrittsPunkt();

    //------ Determine the direction of the projectile

    float wadd = 0.0f;

    // Hurrican is aiming up
    //
    if (Handlung == PlayerActionEnum::SCHIESSEN_O ||
            (Handlung == PlayerActionEnum::SPRINGEN &&
            Aktion[AKTION_OBEN] && !DiagonalAim())) {
        if (Blickrichtung == DirectionEnum::LINKS)
            wadd = 90.0f;
        else
            wadd = -90.0f;
    } else

        // Hurrican aims at the top left
        //
        if (Handlung == PlayerActionEnum::SCHIESSEN_LO ||
            (Handlung == PlayerActionEnum::SPRINGEN && DiagonalAim() < 0))
        wadd = 45.0f;
    else

        // Hurrican is aiming for the top right
        //
        if (Handlung == PlayerActionEnum::SCHIESSEN_RO ||
            (Handlung == PlayerActionEnum::SPRINGEN && DiagonalAim() > 0))
        wadd = -45.0f;

    WinkelUebergabe = 90.0f + wadd;
    Projectiles.PushProjectile(xpos + AustrittX - 4.0f, ypos + AustrittY - 4.0f, GRENADE, this);

    SoundManager.PlayWave(100, 128, 11025, SOUND::GRANATE);
    PowerLinePossible = false;  // Detent button
    Grenades--;                 // Reducing grenades

    // Projectile flame
    FlameTime = 1.0f;
    FlameAnim = GetRandom(2);
}

void PlayerClass::PrepareLightning(bool advanceEffects) {
    if (!advanceEffects || options_Detail < DETAIL_HIGH || lightningLength <= 0.0f)
        return;

    const int points = std::clamp(static_cast<int>(std::ceil(lightningLength / 32.0f)) + 1, 2, MaxBoltPoints);
    if (!Console.Showing)
        changecount -= Timer.sync(1.0f);
    if (changecount > 0 && lightningPoints == points)
        return;

    changecount = (GetRandom(10) + 1) / 10.0f;
    lightningPoints = points;
    for (auto &strand : strahlen) {
        const int shade = GetRandom(6);
        D3DCOLOR color;
        if (shade < 3) {
            const int value = GetRandom(64);
            color = D3DCOLOR_RGBA(value / 2, value, GetRandom(32) + 224, GetRandom(64) + 192);
        } else if (shade < 5) {
            const int value = GetRandom(32);
            color = D3DCOLOR_RGBA(value / 2, value, GetRandom(24) + 64, GetRandom(24) + 192);
        } else {
            const int value = GetRandom(128) + 128;
            color = D3DCOLOR_RGBA(value, value, 255, GetRandom(16) + 128);
        }
        const float halfWidth = GetRandom(4) + 1.0f;
        for (int i = 0; i < points; ++i) {
            const bool end = i == 0 || i == points - 1;
            const float offset = end ? 0.0f : float(GetRandom(32) - 16);
            const float jitter = end ? 0.0f : (GetRandom(17) - 8) / 32.0f;
            // Normalized distances let the last segment follow a turning
            // beam even on frames when we reuse its random offsets.
            const float along = (i + jitter) / (points - 1);
            strand[i * 2] = {offset - halfWidth, along, color, 0, 0};
            strand[i * 2 + 1] = {offset + halfWidth, along, color, 1, 0};
        }
    }
}

void PlayerClass::DrawLightning() {
    if (lightningLength <= 0.0f)
        return;
    const float length = lightningLength;
    lightningLength = 0.0f;  // This view's foreground consumes the prepared beam.
    const auto previous = g_matModelView;
    glm::mat4 beam(1.0f);
    beam[0] = glm::vec4(-lightningDirection.y, lightningDirection.x, 0, 0);
    beam[1] = glm::vec4(lightningDirection * length, 0, 0);
    beam[3] = glm::vec4(lightningOrigin, 0, 1);
    g_matModelView = g_matView * beam;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
    DirectGraphics.SetAdditiveMode();
    DirectGraphics.SetFilterMode(true);
    const int passes = RiesenShotExtra > 0 ? 2 : 1;
    if (options_Detail >= DETAIL_HIGH && lightningPoints >= 2) {
        DirectGraphics.SetTexture(Projectiles.BlitzTexture.itsTexIdx);
        for (int pass = 0; pass < passes; ++pass)
            for (auto &strand : strahlen)
                DirectGraphics.RendertoBuffer(GL_TRIANGLE_STRIP, (lightningPoints - 1) * 2, strand);
    } else {
        const float repeat = std::max(1.0f, length / 32.0f);
        VERTEX2D strip[] = {{-16, 1, 0xFFFFFFFF, 0, 0}, {16, 1, 0xFFFFFFFF, 1, 0},
                            {-16, 0, 0xFFFFFFFF, 0, repeat}, {16, 0, 0xFFFFFFFF, 1, repeat}};
        DirectGraphics.SetTexture(Projectiles.Blitzstrahl[BlitzAnim].itsTexIdx);
        for (int pass = 0; pass < passes; ++pass)
            DirectGraphics.RendertoBuffer(GL_TRIANGLE_STRIP, 2, strip);
    }
    DirectGraphics.SetFilterMode(false);
    DirectGraphics.SetColorKeyMode();
    g_matModelView = previous;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
}

// Distance along the live bolt to the switch, or -1 for a miss. Use the
// continuous 32-pixel beam here so a small switch cannot fall between samples.
float PlayerClass::LightningButtonContact(const GegnerClass &button) const {
    if (Handlung != PlayerActionEnum::BLITZEN || BlitzStart < PLAYER_BLITZ_START || Energy <= 0.0f)
        return -1.0f;

    const glm::vec2 origin(xpos + 35, ypos + 35);
    const glm::vec2 direction(cos_deg(BlitzWinkel - 90.0f), sin_deg(BlitzWinkel - 90.0f));
    const auto &rect = GegnerRect[SHOOTBUTTON];
    const glm::vec2 half((rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f);
    const auto delta = glm::vec2(button.xPos + rect.left, button.yPos + rect.top) + half - origin;
    const float range = 32.0f * std::clamp(BlitzLength + 1, 1, MaxBoltPoints);
    const float distance = glm::dot(delta, direction);
    const float depth = glm::dot(half, glm::abs(direction));
    if (distance <= 0.0f || distance > range + depth)
        return -1.0f;

    // At the rider's feet the switch is inside the wider muzzle flash.
    // Count its bright core when rotating down, even at coarse frame steps.
    const bool atFeet = AufPlattform && AufPlattform->GegnerArt == SHOOTPLATTFORM &&
                        direction.y > 0.5f && distance <= 56.0f;
    const float radius = atFeet ? 24.0f : 16.0f;
    const glm::vec2 normal(-direction.y, direction.x);
    if (std::abs(glm::dot(delta, normal)) > radius + glm::dot(half, glm::abs(normal)))
        return -1.0f;

    const float reach = LightReach(origin, direction, std::min(distance, range));
    return reach + depth >= distance ? reach : -1.0f;
}

// --------------------------------------------------------------------------------------
// Lightning animate and draw
//
// If the flash button has been pressed long enough, the entire flash is displayed
// Otherwise, only the lightning origin of the player
// --------------------------------------------------------------------------------------

bool PlayerClass::DoLightning(bool advanceEffects) {
    clampAngle(BlitzWinkel);

    //------ Lightning animates

    if (advanceEffects && !Console.Showing)
        BlitzCount += Timer.getSpeedFactor();  // Increase the Counter

    if (advanceEffects && BlitzCount > PLAYER_BLITZ_SPEED)  // Exceeded the animation limit?
    {
        BlitzCount = 0.0f;   // Then set Counter back to zero and
        BlitzAnim++;         // Next animation phase
        if (BlitzAnim >= 4)  // Start animation from the beginning?
            BlitzAnim = 0;
    }

    //----- Is the flash already displayed?
    //----- if not, then show the charge

    const glm::vec2 origin(xpos + 35, ypos + 35);
    const glm::vec2 direction(cos_deg(BlitzWinkel - 90.0f), sin_deg(BlitzWinkel - 90.0f));
    const glm::vec2 camera(TileEngine.XOffset, TileEngine.YOffset);
    const bool charging = BlitzStart < PLAYER_BLITZ_START;
    const float range = charging ? 36.0f : 32.0f * std::clamp(BlitzLength + 1, 1, MaxBoltPoints);
    float reach = LightReach(origin, direction, range);
    const auto flash = [&](float distance, int alpha, int glow) {
        const auto center = origin + direction * distance - camera;
        Projectiles.QueueLight(Projectiles.Blitzflash[BlitzAnim], center.x - 33, center.y - 32,
                               D3DCOLOR_RGBA(255, 255, 255, alpha));
        if (options_Detail >= DETAIL_HIGH)
            Projectiles.QueueLight(Projectiles.Blitzflash[3 - BlitzAnim], center.x - 72, center.y - 72,
                                   D3DCOLOR_RGBA(255, 255, 255, glow), 144);
    };
    if (charging) {
        const int intensity = static_cast<int>(BlitzStart * 25.0f);
        flash(reach, intensity, intensity / 5);
        return true;
    }

    // The switch samples the bolt during simulation. Only shorten the visual
    // and damage path here, without applying another impulse per rendered view.
    for (const auto &enemy : Gegner.enemies) {
        if (enemy->Active && enemy->GegnerArt == SHOOTBUTTON) {
            const float contact = LightningButtonContact(*enemy);
            if (contact >= 0.0f)
                reach = std::min(reach, contact);
        }
    }

    RECT_struct Rect;  // rectangle for collision detection
    // A lightning piece is roughly
    Rect.left = 0;  // A 32x32 rectangle estimated
    Rect.top = 0;
    Rect.right = 31;
    Rect.bottom = 31;

    // Rotate rectangles for collision interrogation
    for (float distance = 0; distance < reach; distance += 32.0f) {
        const auto center = origin + direction * std::min(distance + 16.0f, reach);
        const float xstart = center.x - 15;
        const float ystart = center.y - 14;
        // DKS - #ifdef'd this check
#ifndef NDEBUG
        // To show the rects that are checked
        if (DebugMode == true)
            RenderRect(xstart - TileEngine.XOffset, ystart - TileEngine.YOffset, 31, 31, 0x80FFFFFF);
#endif  // NDEBUG

        float xs = xstart;
        float ys = ystart;

        // Check flash for collision with enemies
        for (auto& pEnemy: Gegner.enemies)
        {
            if (pEnemy->Active && pEnemy->Destroyable && pEnemy->GegnerArt != SHOOTBUTTON) {
                // Do the rectangles overlap?
                if (xstart + 31 > pEnemy->xPos && xstart < pEnemy->xPos + GegnerRect[pEnemy->GegnerArt].right &&
                    ystart + 31 > pEnemy->yPos && ystart < pEnemy->yPos + GegnerRect[pEnemy->GegnerArt].bottom) {
                    if (advanceEffects) {
                        // Spraying sparks
                        if (BlitzCount == 0.0f && BlitzAnim % 2 == 0)
                            PartikelSystem.PushPartikel(xs + 12.0f, ys + 12.0f, LASERFUNKE);

                        // Make enemies blink and pull off energy
                        pEnemy->RegisterHit(this);
                        pEnemy->Energy -= Timer.sync(BLITZ_POWER);

                        if (!SoundManager.WaveIsPlaying(SOUND::HIT + pEnemy->HitSound))
                            SoundManager.PlayWave(100, 128, 21000 + SDL_rand(1000), SOUND::HIT + pEnemy->HitSound);
                    }
                }
            }
        }

        // Destroyable walls?
        if (advanceEffects) {
            TileEngine.CheckDestroyableWalls(xs, ys, 0, 0, Rect);
            TileEngine.BlockDestroyRechts(xs, ys, xs, ys, Rect);
            TileEngine.BlockDestroyLinks(xs, ys, xs, ys, Rect);
            TileEngine.BlockDestroyOben(xs, ys, xs, ys, Rect);
            TileEngine.BlockDestroyUnten(xs, ys, xs, ys, Rect);

            if (TileEngine.BlockLinks(xs, ys, xs, ys, Rect) & BLOCKWERT_WASSER &&
                TileEngine.BlockRechts(xs, ys, xs, ys, Rect) & BLOCKWERT_WASSER &&
                TileEngine.BlockOben(xs, ys, xs, ys, Rect) & BLOCKWERT_WASSER &&
                TileEngine.BlockUnten(xs, ys, xs, ys, Rect) & BLOCKWERT_WASSER && GetRandom(80) == 0)
                PartikelSystem.PushPartikel(xs + GetRandom(32), ys + GetRandom(32), BUBBLE);
        }

    }

    const auto impact = origin + direction * reach;
    if (reach < range && advanceEffects && BlitzCount == 0.0f && BlitzAnim % 2 == 0)
        PartikelSystem.PushPartikel(impact.x - 3, impact.y - 2, LASERFUNKE);

    // Merge both caps at close range rather than placing a second flash
    // beyond the surface when the gun is pressed against it.
    constexpr float muzzle = 36.0f;
    if (reach > muzzle + 8.0f)
        flash(muzzle, 255, 48);
    flash(reach, 255, 48);
    lightningOrigin = origin + direction * muzzle - camera;
    lightningDirection = direction;
    lightningLength = std::max(0.0f, reach - muzzle);
    PrepareLightning(advanceEffects);
    return true;
}

// --------------------------------------------------------------------------------------
// BeamBlitz charges
//
// The beam charges slowly, depending on the lightning length differently fast
// --------------------------------------------------------------------------------------

bool PlayerClass::LoadBeam(bool advanceEffects) {
    // Once in a circle, then start again from scratch, in and counterclockwise.
    clampAngle(BlitzWinkel);

    //------ Lightning animates

    if (advanceEffects) {
        BlitzCount += Timer.getSpeedFactor();
        if (BlitzCount > PLAYER_BLITZ_SPEED) {
            BlitzCount = 0.0f;
            BlitzAnim = (BlitzAnim + 1) % 4;
        }
    }

    const glm::vec2 origin(xpos + 35, ypos + 35);
    const glm::vec2 direction(cos_deg(BlitzWinkel - 90.0f), sin_deg(BlitzWinkel - 90.0f));
    const auto center = origin + direction * LightReach(origin, direction, 28.0f);
    const int alpha = std::min(255, static_cast<int>(BlitzStart * 255.0f / PLAYER_BEAM_MAX));
    Projectiles.QueueLight(Projectiles.Blitzflash[BlitzAnim], center.x - 33 - TileEngine.XOffset,
                           center.y - 32 - TileEngine.YOffset, D3DCOLOR_RGBA(255, 255, 255, alpha));

    BeamX = center.x - 3;
    BeamY = center.y - 2;
    if (advanceEffects && BlitzStart < PLAYER_BEAM_MAX) {
        BeamCount -= Timer.sync(1.0f);

        if (BeamCount < 0.0f) {
            BeamCount = 0.1f;

            int const j = GetRandom(360);
            // DKS - pretty obviously a bug, they mean to convert to degrees before calling sin (which takes radians)
            //      When I fixed this, I went ahead and added support for trig lookup table, and support for
            //      rad/deg versions of sin/cos
            // PartikelSystem.PushPartikel (float (BeamX + sin (static_cast<float>(j)) * 50),
            //                               float (BeamY + cos (static_cast<float>(j)) * 50), BEAMSMOKE2, this);
            PartikelSystem.PushPartikel(BeamX + sin_deg(j) * 50.0f, BeamY + cos_deg(j) * 50.0f, BEAMSMOKE2, this);
        }
    }

    return true;
}

// --------------------------------------------------------------------------------------
// Player suffers damage is override == true then also with shield or as wheel
// --------------------------------------------------------------------------------------

void PlayerClass::DamagePlayer(float amount, bool Override) {
    if (Handlung == PlayerActionEnum::TOT || Handlung == PlayerActionEnum::EXPLODIEREN ||
        IsInvulnerable() || !CanBeDamaged || (Shield > 0.0f && !Override))
        return;

    // Consider skill levels
    switch (Skill) {
        case SKILL_EASY:     amount *= 0.3f; break;
        case SKILL_MEDIUM:   amount *= 0.6f; break;
        case SKILL_HARD:     amount *= 1.0f; break;
        case SKILL_HURRICAN: amount *= 2.2f; break;
    }

    // Starting the sound
    // DKS - Added function WaveIsPlaying() to SoundManagerClass:
    if (DamageCounter == 0.0f &&
            Handlung != PlayerActionEnum::RADELN && Handlung != PlayerActionEnum::RADELN_FALL &&
            !SoundManager.WaveIsPlaying(SOUND::ABZUG + SoundOff))
        SoundManager.PlayWave(100, 128, 11025, SOUND::ABZUG + SoundOff);

    // Only wound if no wheel, because as a wheel you are invulnerable
    if ((Handlung != PlayerActionEnum::RADELN &&
            Handlung != PlayerActionEnum::RADELN_FALL) || Override) {
        Energy -= amount;
        if (Energy < 0.0f)
            Energy = 0.0f;

        DamageCounter = 5.0f;

        if (!TileEngine.IsCoopSplit())
            DrawPlayer(true, false);
        WasDamaged = true;
    }
}

// --------------------------------------------------------------------------------------
// Center level so that the player is back in focus
// --------------------------------------------------------------------------------------

void PlayerClass::CenterLevel() {
    TileEngine.XOffset = xpos - 300.0f;
    TileEngine.YOffset = ypos - 280.0f;
}

// --------------------------------------------------------------------------------------
// Calculate weapon levels for the next level
// --------------------------------------------------------------------------------------
#if 0
void PlayerClass::CalcWeaponLevels() {
    /*
        for (int i = 0; i < 3; i++)
            pPlayer->NextWeaponLevel[i] = 3 + (pPlayer->CurrentWeaponLevel[i] - 1) * 2;

        pPlayer->NextWeaponLevel[3] = 3;
    */
}
#endif
// --------------------------------------------------------------------------------------
// Calculate position of projectile flame
// --------------------------------------------------------------------------------------

void PlayerClass::CalcFlamePos() {
    float xoff, yoff;

    // Riding on the flight drone
    if (Handlung == PlayerActionEnum::SACKREITEN) {
        yoff = 1;
        if (Blickrichtung == DirectionEnum::RECHTS)
            xoff = 80.0f;
        else
            xoff = -35.0f;
    }

    // All other handholds
    else {
        if (Handlung == PlayerActionEnum::DUCKEN)
            yoff = 23.0f;
        else
            yoff = 0.0f;

        if (Blickrichtung == DirectionEnum::RECHTS)
            xoff = 66.0f;
        else
            xoff = -33.0f;
    }

    // These offsets are relative to the player, including between firing poses.
    AustrittAnim = 0;
    AustrittX = xoff + (Blickrichtung == DirectionEnum::RECHTS ? -10.0f : 10.0f);
    AustrittY = yoff + 20.0f;

    // And then, depending on the direction of view, set the flame and flare to it.
    if (Blickrichtung == DirectionEnum::RECHTS) {
        if (Handlung == PlayerActionEnum::SPRINGEN) {
            // Are you aiming high?
            if (AimingUp()) {
                // Just for now?
                if (!DiagonalAim()) {
                    AustrittAnim = 2;
                    AustrittX = xoff - 47.0f;
                    AustrittY = yoff - 34.0f;
                }

                // Or weird?
                else {
                    AustrittAnim = 1;
                    AustrittX = xoff - 21.0f;
                    AustrittY = yoff - 12.0f;
                }
            }

            // Normal jumping
            else {
                AustrittAnim = 0;
                AustrittX = xoff - 10.0f;
                AustrittY = yoff + 15.0f;
            }
        }

        else if (Handlung == PlayerActionEnum::LAUFEN) {
            AustrittAnim = 0;
            AustrittX = xoff - 2.0f;
            AustrittY = yoff + 19.0f;
        }

        else if (Handlung == PlayerActionEnum::SCHIESSEN_RO) {
            // Standing still?
            if (WalkLock) {
                AustrittAnim = 1;
                AustrittX = xoff - 25.0f;
                AustrittY = yoff - 8.0f;
            }

            // Or running?
            else {
                AustrittAnim = 1;
                AustrittX = xoff - 21.0f;
                AustrittY = yoff - 12.0f;
            }
        }

        else if (Handlung == PlayerActionEnum::SCHIESSEN_O) {
            AustrittAnim = 2;
            AustrittX = xoff - 49.0f;
            AustrittY = yoff - 33.0f;
        }
    } else {
        if (Handlung == PlayerActionEnum::SPRINGEN) {
            // Are you aiming high?
            if (AimingUp()) {
                // Just for now?
                if (!DiagonalAim()) {
                    AustrittAnim = 2;
                    AustrittX = xoff + 62.0f;
                    AustrittY = yoff - 34.0f;
                }

                // Or weird?
                else {
                    AustrittAnim = 1;
                    AustrittX = xoff + 21.0f;
                    AustrittY = yoff - 12.0f;
                }
            }

            // Normal jumping
            else {
                AustrittAnim = 0;
                AustrittX = xoff + 6.0f;
                AustrittY = yoff + 15.0f;
            }
        }

        else if (Handlung == PlayerActionEnum::LAUFEN) {
            AustrittAnim = 0;
            AustrittX = xoff;
            AustrittY = yoff + 19.0f;
        }

        else if (Handlung == PlayerActionEnum::SCHIESSEN_LO) {
            // Standing still?
            if (WalkLock) {
                AustrittAnim = 1;
                AustrittX = xoff + 21.0f;
                AustrittY = yoff - 8.0f;
            }

            // Or running.
            else {
                AustrittAnim = 1;
                AustrittX = xoff + 8.0f;
                AustrittY = yoff - 10.0f;
            }
        } else if (Handlung == PlayerActionEnum::SCHIESSEN_O) {
            AustrittAnim = 2;
            AustrittX = xoff + 62.0f;
            AustrittY = yoff - 33.0f;
        }
    }
}

// --------------------------------------------------------------------------------------
// Calculate exit point of the projectile
// --------------------------------------------------------------------------------------

glm::vec2 PlayerClass::CalcAustrittsPunkt() {
    CalcFlamePos();
    const glm::vec2 spriteOffset(AustrittX, AustrittY);
    switch (AustrittAnim) {
        // straight flame
        case 0: {
            if (Blickrichtung == DirectionEnum::LINKS)
                AustrittX += 34.0f;
            else
                AustrittX += 4.0f;

            AustrittY += 24.0f / 2.0f - 1.0f;
        } break;

        // obliquely above
        case 1: {
            if (Blickrichtung == DirectionEnum::LINKS)
                AustrittX += 32.0f;
            else
                AustrittX += 8.0f;

            AustrittY += 26.0f;
        } break;

        // top
        case 2: {
            AustrittX += 24.0f / 2.0f;
            AustrittY += 38.0f;
        } break;

        case 3: {
            AustrittX += 40.0f / 2.0f;
            AustrittY += 36.0f / 2.0f;
        } break;
    }
    return spriteOffset;
}

// --------------------------------------------------------------------------------------
// Players out of the level?
// --------------------------------------------------------------------------------------

bool PlayerClass::CheckLevelExit() const {
    // The pipe carries the whole party after its entry cue, even when both
    // suits are still visible in a shared camera.
    if (IsTutorialPipe(NewStage, FesteAktion))
        return SDL_GetTicks() - stageClearStarted >= 350u;

    // Players from level outside?
    return xpos + CollideRect.right < TileEngine.XOffset ||
           xpos + CollideRect.left > TileEngine.XOffset + RENDERWIDTH ||
           ypos + CollideRect.bottom < TileEngine.YOffset ||
           ypos + CollideRect.top > TileEngine.YOffset + RENDERHEIGHT;
}

// --------------------------------------------------------------------------------------
// Players in the exit
// --------------------------------------------------------------------------------------

void PlayerClass::PlayerInExit() {
    for (int p = 0; p < NUMPLAYERS; ++p)
        Player[p].StageClearRunning = false;

    if (RunningTutorial) {
        RunningTutorial = false;
        for (int p = 0; p < NUMPLAYERS; ++p) {
            Player[p].GodMode = false;
            Player[p].DoFesteAktion = false;
        }
        GUI.HideBoxFast();
        SoundManager.StopSongs();
        DisplayHintNr = -1;
        if (NewStage == TUTORIAL_END) {
            StartIntro();
        } else {
            // The tutorial also contains secret warps to specific campaign stages.
            const int destination = NewStage;
            InitNewGame();
            Stage = NewStage = destination;
            InitNewGameLevel();
        }
        return;
    }

    SummaryScreen();
    Stage = NewStage;  // Adjust that we are in the new level

    SpielZustand = GameStateEnum::MAINMENU;
    Console.Hide();

    // Tutorial Level? Then back to the main menu normally
    //

    if (Stage == TUTORIAL_END) {
        NewStage = -1;
        Stage = -1;
        pMenu->AktuellerZustand = MENUZUSTAND_MAINMENU;
        GUI.HideBoxFast();
        SoundManager.StopSong(MUSIC::STAGECLEAR, false);
    }

    // All levels through? then start outtro
    //

    else if (Stage > MAX_LEVELS)
        StartOuttro();

    // Otherwise, Savegame Menu
    //

    else {
        pMenu->LoadSavegames();
        pMenu->AktuellerPunkt = 0;
        pMenu->AktuellerZustand = MENUZUSTAND_SAVEGAME;
    }
}

// --------------------------------------------------------------------------------------
// All the players on a flight drone?
// --------------------------------------------------------------------------------------

bool PlayerClass::Riding() const {
    for (int p = 0; p < NUMPLAYERS; p++)
        if (Player[p].Handlung != PlayerActionEnum::SACKREITEN &&
                Player[p].Handlung != PlayerActionEnum::DREHEN &&
                Player[p].Handlung != PlayerActionEnum::TOT)
            return false;

    return true;
}

// --------------------------------------------------------------------------------------
// Level at flight drone Passage Scrolling
// --------------------------------------------------------------------------------------

void PlayerClass::ScrollFlugsack() {
    bool BeideFrei = true;

    for (int p = 0; p < NUMPLAYERS; p++)
        if (Player[p].FesteAktion > -1)
            BeideFrei = false;
    if (!FlugsackFliesFree && Riding() && BeideFrei)
        TileEngine.YOffset -= Timer.sync(PLAYER_FLUGSACKSPEED);
}

// --------------------------------------------------------------------------------------
// Cycling weapons
// --------------------------------------------------------------------------------------

void PlayerClass::checkWeaponSwitch() {
    // Recordings from older builds can contain a direct weapon choice.
    if (DEMOPlaying && !Console.Showing) {
        for (int weapon = 0; weapon < RetiredWeaponSlots; ++weapon)
            if (Aktion[AKTION_WAFFEN_CYCLE + 1 + weapon] && (weapon == 0 || CurrentWeaponLevel[weapon] > 0))
                SelectedWeapon = weapon;
    }
    const bool next = Aktion[AKTION_WAFFEN_CYCLE];
    const bool previous = Aktion[AKTION_WAFFEN_PREV];
    const bool nextPressed = next && !nextWeaponHeld;
    const bool previousPressed = previous && !previousWeaponHeld;
    nextWeaponHeld = next;
    previousWeaponHeld = previous;
    if (nextPressed == previousPressed)
        return;

    constexpr int weapons = 3;
    const int step = nextPressed ? 1 : weapons - 1;
    int weapon = SelectedWeapon;
    for (int i = 0; i < weapons; ++i) {
        weapon = (weapon + step) % weapons;
        if (CurrentWeaponLevel[weapon] > 0) {
            SelectedWeapon = weapon;
            return;
        }
    }
}

// DKS - Player sprites are no longer static globals, but instead class member vars:
//      This function will load the sprites specific to each player. If
//      player_num is 0, it will load Player 1's sprites, or Player 2's otherwise.
void PlayerClass::LoadSprites() {
    if (SpritesLoaded)
        return;

    SpritesLoaded = true;
    std::string prefix;

    if (PlayerNumber == 1)
        prefix = "p2_";
    else
        prefix = "p1_";

    // Idle
    PlayerIdle.LoadImage(prefix + "hurri_idle.png", 350, 320, 70, 80, 5, 4);

    // Cuckolds
    PlayerKucken.LoadImage(prefix + "hurri_kucken.png", 140, 80, 70, 80, 2, 1);

    // Circuses
    PlayerIdle2.LoadImage(prefix + "hurri_idleumkuck.png", 980, 320, 70, 80, 14, 4);

    // Running
    PlayerRun.LoadImage(prefix + "hurri_laufen.png", 350, 320, 70, 80, 5, 4);

    // Watch/shoot diagonally
    PlayerDiagonal.LoadImage(prefix + "hurri_shootdiagonal.png", 140, 80, 70, 80, 2, 1);

    // Looking high/shooting
    PlayerOben.LoadImage(prefix + "hurri_shootup.png", 140, 80, 70, 80, 2, 1);

    // Ducks
    PlayerCrouch.LoadImage(prefix + "hurri_crouch.png", 140, 80, 70, 80, 2, 1);

    // Jump normal, diagonal and upwards
    PlayerJump.LoadImage(prefix + "hurri_jump.png", 280, 240, 70, 80, 4, 3);
    PlayerJumpDiagonal.LoadImage(prefix + "hurri_jumpschraeg.png", 280, 240, 70, 80, 4, 3);
    PlayerJumpUp.LoadImage(prefix + "hurri_jumpup.png", 280, 240, 70, 80, 4, 3);

    // All-round shot
    PlayerBlitz.LoadImage(prefix + "hurri_rundumschuss.png", 490, 480, 70, 80, 7, 6);

    // Pigs
    PlayerPiss.LoadImage(prefix + "hurri_pissen.png", 490, 240, 70, 80, 7, 3);

    // Flight drone
    PlayerRide.LoadImage(prefix + "hurri_ride.png", 450, 480, 90, 120, 5, 4);

    // Studded wheel
    PlayerRad.LoadImage(prefix + "hurri_rad.png", 140, 70, 35, 35, 4, 2);
}
