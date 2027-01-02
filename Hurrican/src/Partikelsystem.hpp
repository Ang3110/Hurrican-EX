// File : Partikelsystem.hpp

// --------------------------------------------------------------------------------------
//
// Particle system for Hurrican's for sparks, clouds of smoke, cartridge cases, etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _PARTIKELSYSTEM_HPP_
#define _PARTIKELSYSTEM_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "DX8Sprite.hpp"
#include "Player.hpp"

// DKS - For new pooled memory manager and grouped drawlists of particles to render:
#include "DataStructures.hpp"

#include <algorithm>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

//----- Particles rendered normally or only with alphablending

enum {
  BULLET = 0,                  // Cartridge case
  EXPLOSION_MEDIUM = 2,        // Medium-sized explosion
  EXPLOSION_MEDIUM2 = 3,       // Medium-sized explosion No. 2
  EXPLOSION_MEDIUM3 = 4,       // Medium-sized explosion No. 3
  EXPLOSION_GREEN = 5,         // Green medium-sized explosion
  EXPLOSION_BIG = 6,           // Large explosion
  EXPLOSION_GIANT = 10,        // Giant Explosion
  EXPLOSION_ALIEN = 11,        // Giant Explosion
  BLUE_EXPLOSION = 12,         // Blue small explosion
  SPLITTER = 13,               // Small animated splitter
  PIRANHATEILE = 14,           // Parts of a Broken Piranha
  PIRANHATEILE2 = 15,          // Parts of a broken giant piranha
  PIRANHABLUT = 16,            // Blood of a Broken Piranha
  ROCKSPLITTER = 17,           // Brocks of a broken boulder
  ROCKSPLITTERSMALL = 18,      // small chunks of a broken boulder;
  ROCKSPLITTERSMALLBLUE = 19,  // Little chunks of a broken stalagtite
  SPIDERSPLITTER = 20,         // little chunks of a broken spider :P
  SPIDERSPLITTER2 = 21,        // little chunks of a broken spider :P
  SPIDERGRENADE = 22,          // Spider grenade (not a shot as it can not hit players)
  EVILSMOKE = 23,              // Shadow of EvilHurrican left
  EVILSMOKE2 = 24,             // Shadow of EvilHurrican on the right
  STELZE = 25,                 // Leg of a stilt walker
  STELZHEAD = 26,              // Head of a stilt walker
  SMOKE2 = 27,                 // Smoke2
  EXPLOSION_GIGA = 28,         // Giant Explosion

  SMOKE3 = 29,     // Like smoke, it just rises.
  SMOKE3_RO = 30,  // Smoke3 to the top right
  SMOKE3_R = 31,   // Smoke3 to the right
  SMOKE3_RU = 32,  // Smoke3 to the bottom right
  SMOKE3_U = 33,   // Smoke3 downwards
  SMOKE3_LU = 34,  // Smoke3 to the left
  SMOKE3_L = 35,   // Smoke3 to the left
  SMOKE3_LO = 36,  // Smoke3 to the top left

  SMOKEBIG = 37,         // Large smoke plume
  SMOKEBIG2 = 38,        // Large smoke plume
  SMOKEBIG_OUTTRO = 99,  // Large smoke plume

  MADEBLUT = 39,        // Blood of the maggot
  SPAWNDROP = 40,       // Water droplet that is spit by the particle spawner
  BLATT = 41,           // Twisting leaf from the plant
  BLATT2 = 42,          // Whirling Leaves from the Particle Spawner
  NESTLUFT = 43,        // Whirling wasp nest after launch =
  FLOATSMOKE = 44,      // Smoke of the small floating platform
  THUNDERBOLT = 45,     // Flash + Thunder (screen flickers up shortly)
  REGENTROPFEN = 46,    // Raindrops
  FOG = 47,             // Mist particles
  HALSWIRBEL = 48,      // Cervical vertebrae of the MetalHead Boss
  KAPUTTETURBINE = 49,  // Broken Turbine of MetalHead Boss
  SCHNEEFLOCKE = 50,    // A snowflake
  // DKS - NOTE: the game originally had only one type of particle art for when the player
  //            blue up, which is HURRITEILE. I added a HURRITEILE_P2 set of particles further
  //            below colored blue for when player 2 blows up.
  HURRITEILE = 51,     // Parts of the hurri when it exploded =)
  BOULDER_SMALL = 52,  // Small blue boulder

  WASSER_SPRITZER2 = 53,  // Water splash when the player hops into the water
  WASSER_SPRITZER = 54,   // Water splash when the player hops out of the water
  LAVA_SPRITZER = 55,     // Lava splashes in the case of hops
  LAVA_SPRITZER2 = 56,    // Splashing of lava when jumping out

  LAVAKRABBE_KOPF = 57,  // Head of lava crab
  LAVAKRABBE_BEIN = 58,  // Leg of the lava crab

  SPIDERPARTS = 59,   // Spider-pieces on the assembly line
  KETTENTEILE = 60,   // Left chain arm
  KETTENTEILE2 = 61,  // Right chain arm
  KETTENTEILE3 = 62,  // Center chain arm
  KETTENTEILE4 = 63,  // Chain link

  SMOKE = 64,            // Smoke
  DUST = 65,             // Dust
  SCHROTT1 = 66,         // Scrap pit1
  SCHROTT2 = 67,         // Scrap pit1
  BULLET_SKELETOR = 68,  // Cartridge case from the last end boss
  GLASSPLITTER = 69,     // Glass shards from the tube

  SCHNEEFLOCKE_END = 70,  // A snowflake for the outtro

  // Parts of the exploded Hurrican :

  HURRITEILE_ARM1 = 80,
  HURRITEILE_ARM2 = 81,
  HURRITEILE_BEIN1 = 82,
  HURRITEILE_BEIN2 = 83,
  HURRITEILE_KOPF = 84,
  HURRITEILE_WAFFE = 85,
  HURRITEILE_TORSO = 86,

  // DKS - Player = 2, sprite is blue, so I added separate particles and particle art for them
  //      that are colored blue, using some unused space between particles 86-100
  HURRITEILE_P2 = 87,  // Parts of the hurri when it exploded =)
  HURRITEILE_P2_ARM1 = 88,
  HURRITEILE_P2_ARM2 = 89,
  HURRITEILE_P2_BEIN1 = 90,
  HURRITEILE_P2_BEIN2 = 91,
  HURRITEILE_P2_KOPF = 92,
  HURRITEILE_P2_WAFFE = 93,
  HURRITEILE_P2_TORSO = 94,

  //----- Particles rendered with additive alphablending

  ADDITIV_GRENZE = 100,
  FUNKE = 100,   // Red spark
  FUNKE2 = 101,  // Green spark
  LASERFUNKE = 103,
  LASERFUNKE2 = 104,
  WASSERTROPFEN = 106,          // Sprinkler when entering the water
  WASSERTROPFEN2 = 107,         // Spray when entering the acid
  BUBBLE = 108,                 // Air bubbles under water
  LASERFLAME = 111,             // Luminous effect for the crawler laser
  LASERFLAMEPHARAO = 112,       // The Pharaoh’s Eyes are the Light of Hell.
  PHARAOSMOKE = 113,            // Lighting effect for Pharaoh's head laser
  SHIELD = 114,                 // Protective shield star
  ROCKETSMOKE = 115,            // Smoke from a rocket
  ROCKETSMOKEBLUE = 116,        // Blue smoke
  ROCKETSMOKEGREEN = 117,       // Green smoke
  FLUGSACKSMOKE = 118,          // Smoke of the flight sack left
  FLUGSACKSMOKE2 = 119,         // Smoke of the flight sack right
  EVILFUNKE = 120,              // Spark of Evil Blitz
  EVILROUNDSMOKE = 121,         // Smoke of the all-round shot of Evil Hurrican
  BEAMSMOKE = 122,              // Lightning beam smoke
  BEAMSMOKE2 = 123,             // Smoke when charging the flash beam
  BEAMSMOKE3 = 124,             // Smoke when the flash beam explodes
  BEAMSMOKE4 = 125,             // Smoke when the flash beam explodes
  BEAMSMOKE5 = 126,             // Kringel when the flash beam explodes
  SNOWFLUSH = 127,              // Snowstorms
  WATERFLUSH = 128,             // Waterfall Smoke
  WATERFLUSH2 = 129,            // Waterfall Smoke
  WATERFLUSH_HIGH = 130,        // Waterfall Smoke
  WATERFLUSH_HIGH2 = 131,       // Water splash smoke
  UFOLASERFLARE = 132,          // Flare of the UFO Laser
  ROBOMANSMOKE = 133,           // Smoke of the flight sack right
  STELZFLARE = 134,             // Flare of the Stelzsack Laser
  LONGFUNKE = 135,              // Long spark that draws a track (line)
  WATERFUNKE = 136,             // Water splash that pulls a trail
  KRINGEL = 137,                // The Kringel Particles That Specify a New Weapon Level
  KRINGELR = 138,               // rot
  KRINGELB = 139,               // Blue
  KRINGELG = 140,               // Green
  KRINGELHB = 141,              // Light blue
  TURBINESMOKE = 142,           // Particles sucked into the turbine of the Metalhead Boss
  MINIFLARE = 143,              // Flare from the Lava Ball sailing down
  GRENADEFLARE = 144,           // Lighting up on grenades
  EXPLOSIONFLARE = 145,         // Lighting up on grenades
  EXPLOSIONFLARE2 = 146,        // Lighting at purple shot
  SCHLEIM = 147,                // Slime
  SCHLEIM2 = 148,               // Slime alien with mouth
  SHOCKEXPLOSION = 149,         // Shock wave in player explosion
  SHOTFLARE = 150,              // Lights in case of projectile explosion yellow
  SHOTFLARE2 = 151,             // Lights green during projectile explosion
  EXTRACOLLECTED = 152,         // Lights when collecting an extra
  LASERFLARE = 153,             // Flare when the laser strikes
  EXPLOSION_MEDIUM2_ADD = 154,  // The coolest explosion
  EXPLOSION_MEDIUM3_ADD = 155,  // The coolest explosion
  EXPLOSION_TRACE = 156,        // Drawing a Path of Explosions
  EXPLOSION_REGULAR = 157,      // Smaller explosion in yellow, which always happens the same
  DIAMANTCOLLECTED = 158,       // Lamps collected for diamond
  LILA = 159,                   // Purple lights
  EXPLOSION_KRINGEL = 160,      // Kringle/pressure wave in case of explosion
  DRACHE_SMOKE = 161,           // Drawing of the dragon
  FIREBALL_SMOKE = 162,         // Smoke of the mini-dragon fireball
  EXPLOSION_TRACE_END = 163,    // Changeable in size
  LAVADUST = 164,               // Sparks of lava
  KRINGELSECRET = 165,          // The Kringel Particles at the Secret
  TEXTSECRET = 166,             // Text "Secret"

  // Particles without graphics
  LILA2 = 167,  // Purple glow falls down
  LILA3 = 168,  // Purple light flies left

  MAX_PARTIKELGFX = 169,  // Maximum number of different graphics
};

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Particle class (values for ONE particulate)
// --------------------------------------------------------------------------------------

class PartikelClass {
  private:
    // DKS - Changed from int to uint8_t:
    uint8_t red, green, blue, alpha;  // Colour values of the particle

    // DKS - Never used, disabled:
    // D3DCOLOR			Color;						// Colour of the particle

    float xSpeed, ySpeed;  // particulate velocity
    float xAcc, yAcc;      // Acceleration of the particle

    // DKS - Changed from int to int16_t:
    uint16_t AnimPhase, AnimEnde;  // Current phase and final phase

    float AnimSpeed, AnimCount;  // Anim Speed and Counter
    bool Rotate;                 // Maybe it's rotating?
    float Rot;                   // Rotation
    float RotDir;                // Direction
    bool BounceWalls;            // ricochet on walls?
    bool OwnDraw;                // Extras for rendering?
    bool RemoveWhenOffScreen;    // Do you want to leave when outside of the Screeen?

  public:
    float xPos, yPos;        // Particle position
    float xPosOld, yPosOld;  // Old position

    // DKS - Changed from int to int16_t:
    int16_t PartikelArt;  // Type of particulate (see definitions)

    float Lebensdauer;  // How long does the particle exist?

    // DKS - Moved construction duties into CreatePartikel(), since all partikels are
    //      created there anyway and constructor was doing unnecessary work.
    //      NOTE: The primary reason construction has been eliminated is to support the new
    //      pooled memory manager (see DataStructures.h), which stores an array of
    //      pre-constructed objects from which it assigns new ones.
    // PartikelClass();							// Constructor
    PartikelClass(){};   // Constructor
    ~PartikelClass(){};  // Destructor
    void CreatePartikel(float x,
                        float y,
                        int Art,  // Generate certain particles
                        PlayerClass *pParent = nullptr);
    void Run();     // Animate and move particles
    bool Render();  // Displaying particles

    // DKS: Found that colors were getting set unsafely in Run() and elsewhere, and I
    //      also converted the r,g,b,a member vars to uint8_t; these ensure safety:
    void SetRed(int value) {
        red = static_cast<uint8_t>(std::clamp(value, 0, 255));
    }

    void SetGreen(int value) {
        green = static_cast<uint8_t>(std::clamp(value, 0, 255));
    }

    void SetBlue(int value) {
        blue = static_cast<uint8_t>(std::clamp(value, 0, 255));
    }

    void SetAlpha(int value) {
        alpha = static_cast<uint8_t>(std::clamp(value, 0, 255));
    }

    PlayerClass *m_pParent;
};

// --------------------------------------------------------------------------------------
// Particle System Class, Linked List that includes all particles
// --------------------------------------------------------------------------------------

class PartikelsystemClass {
    friend class PartikelClass;

  private:

    int MAX_PARTIKEL;  // What is
    int CurrentPartikelTexture;     // Current texture of the particles
    std::vector<PartikelClass *> impactLights;
    void DrawParticle(PartikelClass *particle);
    float xtarget, ytarget;         // Target point to which specific particles are directed
    float ThunderAlpha;             // Alpha for Blitz
    unsigned char ThunderColor[3];  // Colour of flash (r, g, b)

    // DKS - New, simple pooled memory manager decreases alloc/dealloc overhead: (see DataStructures.h)
#ifndef USE_NO_MEMPOOLING
    MemPool<PartikelClass, 5000> particle_pool;
#endif

  public:

    std::list<PartikelClass*> particles; 

    PartikelsystemClass();   // Constructor
    ~PartikelsystemClass();  // Destructor

    // DKS - PartikelsystemClass is now a static global, instead of dynamically allocated
    //      pointer, so moved the loading of sprites from its constructor to this new
    //      function:
    void LoadSprites();

    bool PushPartikel(float x, float y, int Art,
                      PlayerClass *pParent = nullptr);  // Add particles "kind"

    void ClearDeadParticles();          // Removes all dead particles
    void ClearAll();                    // Delete all objects
    int GetNumPartikel() const;         // Return the number of particles
    void DoPartikel(bool draw = true);
    void DoPartikelSpecial(bool ShowThem);  // Animate/indicate all particles in the list
    void DrawOnly();                    // Show all particles in the list only
    void DrawImpactLights();
    void DoThunder();
    void ClearPowerUpEffects();
    void SetParticleCount();  // Set maximum depending on the level of detail
    void SetTarget(float x, float y);
    void SetThunderColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    void ResetPartikelTexture() { CurrentPartikelTexture = -1; }
};


// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern PartikelsystemClass PartikelSystem;
extern DirectGraphicsSprite PartikelGrafix[MAX_PARTIKELGFX];  // Graphs of the Particles

#endif
