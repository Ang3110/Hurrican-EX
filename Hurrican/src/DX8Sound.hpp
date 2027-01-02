// File : DX8Sound.hpp

// --------------------------------------------------------------------------------------
//
// DirectSound class for playing wave files
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

/********************************************************************************
  DKS - IMPORTANT NOTE:
  I overhauled this and DX8Sound.h, cleaning up and adding class interfaces,
  fixing bugs, and improving SDL support throughout. The most fundamental
  change is that SoundManagerClass now monitors sound channels individually.
********************************************************************************/

#ifndef _DX8SOUND_HPP_
#define _DX8SOUND_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------
#include <string>
#include <vector>

#include "SDL_fmod.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr int MAX_SOUNDS = 140;  // Number of different sound effects
constexpr int MAX_SONGS = 15;    // Number of different pieces of music

// Definitions of the individual sound effects

namespace SOUND {

enum {
  SPREADSHOT = 0,     // Spreadshot
  LASERSHOT = 1,      // Lasershot
  BOUNCESHOT = 2,     // Bounceshot
  EXPLOSION1 = 3,     // Explosion 1 easily
  EXPLOSION2 = 4,     // Large explosion 2
  EXPLOSION3 = 5,     // Explosion 3 medium
  EXPLOSION4 = 6,     // Explosion 4 medium
  WALKERGIGGLE = 7,   // Walker gets shattered
  CANON = 8,          // Cannon shot
  CLICK = 9,          // Click
  COLLECT = 10,       // Extra collected
  SPREADHIT = 11,     // Spread Shot Hit
  POWERLINE = 12,     // Powerline Sound
  LANDEN = 13,        // Hurrican lands after jump
  WATERIN = 14,       // Jumping into the water
  WATEROUT = 15,      // Jumping out of the water
  FEUERFALLE = 16,    // Fire-trap goes on
  DIVE = 17,          // Diving noise
  ABZUG = 18,         // Player loses energy
  ABZUG_P2 = 19,      // Player loses energy
  FUNKE = 20,         // Bruzel Sound for the spark particles
  FUNKE2 = 21,        // Bruzel Sound for the spark particles
  FUNKE3 = 22,        // Bruzel Sound for the spark particles
  FUNKE4 = 23,        // Bruzel Sound for the spark particles
  GRANATE = 24,       // Shooting grenades
  STONEFALL = 25,     // The rock falls
  STONEEXPLODE = 26,  // Stone is broken =
  ROCKET = 27,        // Rocket is shot down
  PRESSE = 28,        // Steel press is starting
  AMMO = 29,          // grenades zb collected
  KOTZEN = 30,        // Bratklops puked
  MADE = 31,          // Made Explosive
  DRONE = 32,         // Projectile of the drone
  DROP = 33,          // Water drops into the water =
  THUNDER = 34,       // Thunder for the lightning strike
  UPGRADE = 35,       // Weapons upgrade
  COLUMN = 36,        // Column falls over
  SWITCH = 37,        // Switch is flipped over
  DOOR = 38,          // Door lock goes up
  DOORSTOP = 39,      // The door is lifted
  SCHLEIM = 40,       // The door is lifted
  MESSAGE = 41,       // MessageBox
  MUSHROOMJUMP = 42,  // Jumping on the mushroom head
  STEAM = 43,         // Steam sound
  STEAM2 = 44,        // Steam sound2
  HIT = 45,           // Enemies hit, metal
  HIT2 = 46,          // Enemies hit, organic
  LILA = 47,          // Purple lasers
  FIREBALL = 48,      // What is it?
  TAKEOFF = 49,       // "Something" starts
  LAUGH = 50,         // Crimean pool
  STANDUP = 51,       // Skeletor stands on
  GATLING = 52,       // Skeletor Gun
  GLASSBREAK = 53,    // Mutant tube exploded
  MUTANT = 54,        // Mutant jumps/dies
  HEART1 = 55,        // Heartbeat
  HEART2 = 56,        // Heartbeat2 =)
  SECRET = 57,
  FLAMETHROWER = 58,
  FLAMETHROWER2 = 59,

  // Voices on collected extras
  VOICE_EXTRALIFE = 60,
  VOICE_SPREAD = 61,
  VOICE_LASER = 62,
  VOICE_BOUNCE = 63,
  VOICE_LIGHTNING = 64,
  VOICE_SHIELD = 65,
  VOICE_POWERUP = 66,
  VOICE_WHEELPOWER = 67,
  VOICE_POWERLINE = 68,
  VOICE_GRENADE = 69,
  VOICE_SMARTBOMB = 70,
  VOICE_RAPIDFIRE = 71,
  VOICE_SUPERSHOT = 72,

  // Endeemy Sounds
  PHARAORAMM = 73,     // Pharaoh's head rammed the wall
  PHARAODIE = 74,      // Pharaoh's head died
  SPIDERSCREAM = 75,   // Spider's cry
  SPIDERWALK = 76,     // Spinning noise
  SPIDERLASER = 77,    // Spider Giant Laser Charging Noise
  SPIDERGRENADE = 78,  // Giant spider shoots shell
  BLITZHIT = 79,       // Evil Blitz hits
  BLITZHIT2 = 80,      // Evil Blitz hits
  BRATLASER = 81,      // Bratklop lasers
  KLONG = 82,          // Metal skull bites
  GOLEMLOAD = 83,      // Charging sound from Golemklops
  GOLEMSHOT = 84,      // Projectile from Golemklops

  MARIO = 85,  // Pipe in the tutorial

  // Looping sounds
  // The flash sound must be loaded for both players
  BLITZSTART = 100,     // Charged lightning weapon
  BLITZSTART_P2 = 101,  // Charged lightning weapon
  BLITZENDE = 102,      // Lightning weapon released
  BLITZENDE_P2 = 103,   // Lightning weapon released
  BLITZ = 104,          // Lightning weapon, is looped
  BLITZ_P2 = 105,       // Lightning weapon, is looped
  BEAMLOAD = 106,
  BEAMLOAD_P2 = 107,
  BEAMLOAD2 = 108,
  BEAMLOAD2_P2 = 109,
  CHAIN = 110,

  // Sounds for sound triggers
  //
  TRIGGER_START = 120,

  WASSERFALL = 120,  // Sound Trigger 0
  DAMPF = 121,       // Sound Trigger 1
  WIND = 122,        // Sound Trigger 2
};

} // namespace

namespace MUSIC {

// Definitions of the individual pieces of music
enum {
  STAGEMUSIC = 0,  // Level music
  INTRO = 1,       // Intro music
  CREDITS = 2,     // Credits music
  MENU = 3,        // Menu mucosa
  VORSPANN = 4,    // Title: Music
  VORSPANN2 = 5,   // Title: Music 2
  STAGECLEAR = 6,  // Stage clear music
  GAMEOVER = 7,    // Game over music
  LOADING = 8,     // Loading music
  HIGHSCORE = 9,   // Highscore muffler
  BOSS = 10,       // Boss music (different in each level)
  CRACKTRO = 11,   // Crack intro music
  PUNISHER = 12,   // Music for the Punisher
  OUTTRO = 13,     // Music for credits
  FLUGSACK = 14    // Music for flight drone mode
};

} // namespace

// Fade states for in wave
enum class FadeModeEnum {
  NON,
  IN,
  OUT,
  FULL
};

//---------------------------------------------------------------------------------------
// Structures
//---------------------------------------------------------------------------------------

struct SOUNDMANAGER_PARAMETERS {
    int GlobalMusicVolume;  // Global music volume (0-100)
    int GlobalSoundVolume;  // Global sound volume (0-100)
    int Mixrate;
    int MaxSoftwareChannels;
    int Flags;
};

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------
// Class Declaration (Song)
//---------------------------------------------------------------------------------------

// DKS - Added:
class SongClass {
  public:
    MUSIC_MODULE *data;         // MOD data
    float vol;                  // Volume
    float fade_speed;           // Current Fading Speed and Direction
    int fade_end_vol;           // Fading border
    bool pause_when_fade_ends;  // Break before/after fading?

    // DKS - Added boolean to specify if the song plays looped or not:
    bool looped;

    // DKS - Added boolean to specify if a song is paused or not:
    bool paused;

    bool was_playing;  // Was this song playing before calling PausePlaying()?

    SongClass()
        : data(nullptr),
          vol(100),
          fade_speed(0),
          fade_end_vol(0),
          pause_when_fade_ends(false),
          looped(true),
          paused(false),
          was_playing(false) {}
    ~SongClass() = default;
};

//---------------------------------------------------------------------------------------
// Class Declaration (Soundeffect Wave File)
//---------------------------------------------------------------------------------------

// DKS - Added:
class SampleClass {
  public:
    SOUND_SAMPLE *data;
    bool looped;
    SampleClass() : data(nullptr), looped(false) {}
    ~SampleClass() = default;
};

// DKS - Added:
class ChannelClass {
  public:
    FadeModeEnum fade_mode;  // Is the effect fading?
    uint8_t panning;
    uint8_t pending_pan;
    int16_t pending_vol;  // If -1, there is no pending volume/pan changes (from Trigger_SoundTrigger.cpp presumably)
    int16_t sound_num;    // If sound_num is -1, the channel is not in use.
    bool paused;
    bool is3D;  // Is this a channel whose panning/volume gets updated based on distance to player?
    float vol;
    int xpos, ypos;  // If this is a 3D channel, this stores its origin point

    ChannelClass()
        : fade_mode(FadeModeEnum::NON),
          panning(128),
          pending_pan(128),
          pending_vol(-1),
          sound_num(-1),
          paused(false),
          is3D(false),
          vol(100.0f),
          xpos(0),
          ypos(0) {}
};

//---------------------------------------------------------------------------------------
// Class Declaration (SoundManager)
//---------------------------------------------------------------------------------------

class SoundManagerClass {
  private:
    // DKS - Added a vector to that tracks channel usage:
    std::vector<ChannelClass> channels;

    SongClass songs[MAX_SONGS];
    SampleClass sounds[MAX_SOUNDS];
    float musicMasterGain = 1.0f;

    bool InitFMOD(SOUNDMANAGER_PARAMETERS smpp);  // FMOD initol

    // DKS - Added these:
    void UpdateChannels();
    void Update3DChannel(int ch);
    void UpdateSongs();

  public:
    float g_music_vol;  // Global music volume (0-100)
    float g_menu_vol = 50.0f;   // Menu navigation and confirmation clicks
    float g_sound_vol;  // Global sound volume (0-100)

    int num_channels;        // Number of sound channels sound library actually gave us
    int most_channels_used;  // Number of sound channels used

    SoundManagerClass() : g_music_vol(100), g_sound_vol(100), num_channels(0), most_channels_used(0) {}

    // DKS - Class longer needs a destructor, it now uses Init() and Exit()
    //~SoundManagerClass	();								// Destructor

    // DKS - Added these two to support a single, static global SoundManagerClass:
    void Init();
    void Exit();

    void SetVolumes(float sound_vol, float music_vol, float menu_vol);  // Setting new global volumes

    // DKS - Added default parameter loop to specify if the song should loop:
    // bool LoadSong	(const char *Filename, int Nr);		// Loading songs
    void LoadSong(const std::string &filename, int nr, bool loop = true);  // Loading songs

    void PlaySong(int nr, bool resuming_paused_song);  // Play song (from break or new)
    void StopSong(int nr, bool paused);                // Stop the song (pause or completely)

    // DKS - Added function to unload a song (game was leaving some songs loaded, like the
    //      Cracktro, Outtro and Intro music
    void UnloadSong(int nr);  // Free a song's data (stopping it first)

    void StartFlightMusic();
    void StopSongs();  // All songs stop
    void StopSounds();
    void SetSongVolume(int nr, float volume);  // Setting Volume in the Song

    // DKS - Added:
    void ResetAllSoundVolumes();

    void Update();  // Editing Channel and Fades
    void FadeSong(int nr,
                  float speed,
                  int end,  // Song on/off fade
                  bool pause_when_fade_ends);
    void FadeWave(int nr, FadeModeEnum mode);  // Fade Mode
    void LoadWave(const std::string &filename,
                  int nr,  // Loading sound
                  bool looped);

    // Frequencies in the original game are absolute sample rates in Hz.
    int PlayWave(int vol, int pan, int frequency, int nr);
    int PlayWave3D(int x, int y, int frequency, int nr);

    void StopWave(int nr);  // Stop Wave

    // DKS - Added these:
    void UnloadWave(int nr);
    void PauseSounds();
    void UnpauseSounds();

    void PauseSongs();    // All playing songs stop
    void UnpauseSongs();  // Play all stopped songs

    // DKS - Added all these, primarily to prevent the rest of the game from having to
    //      call the underlying sound API directly, as it was before.
    bool SongIsPlaying(int nr);
    bool SongIsPaused(int nr);
    void StopChannel(int ch);
    void SetChannelVolume(int ch, float new_vol);
    void SetChannelPanning(int ch, int pan);
    bool WaveIsPlaying(int nr) const;
    bool WaveIsPlayingOnChannel(int nr, int ch) const;
    int GetChannelWaveIsPlayingOn(int nr) const;
    void SetPendingChannelVolumeAndPanning(int ch, int new_vol, int new_pan);

    // DKS - Added #ifdef block around features SDL_mixer lacks:
};

// Externs
extern SoundManagerClass SoundManager;
#endif
