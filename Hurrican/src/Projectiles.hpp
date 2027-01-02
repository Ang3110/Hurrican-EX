// File : Projectiles.hpp

// --------------------------------------------------------------------------------------
//
// Projectiles (Gunshots) for Hurrican
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _PROJECTILES_HPP_
#define _PROJECTILES_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------
#include "DX8Sprite.hpp"
#include "Player.hpp"

// DKS - For new pooled memory manager and grouped drawlists of projectiles to render:
#include "DataStructures.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

// Shots rendered with normal alpha

enum {
  SPREADSHOT = 0,      // Player’s SpreadShot
  SPREADSHOT2 = 1,     // Player’s SpreadShot
  SPREADSHOTBIG = 2,   // Giant SpreadShot of the Player
  SPREADSHOTBIG2 = 3,  // Giant SpreadShot of the Player

  BOUNCESHOT1 = 4,       // BounceShot of the player level large
  BOUNCESHOT2 = 5,       // BounceShot of the player level average
  BOUNCESHOT3 = 6,       // BounceShot of the player level small
  BOUNCESHOT2_LONG = 7,  // BounceShot of the player level medium, lasts longer =)
  BOUNCESHOT3_LONG = 8,  // BounceShot of the player level medium, lasts longer =)

  BOUNCESHOTBIG1 = 9,   // Giant BounceShot of Player Level Big
  BOUNCESHOTBIG2 = 10,  // Giant BounceShot of the player level medium
  BOUNCESHOTBIG3 = 11,  // Giant BounceShot of Player Level Small

  LASERSHOT = 12,      //          Laser of the player
  LASERSHOT2 = 13,     //          Laser of the player
  LASERSHOTBIG = 14,   // Giant laser of the player
  LASERSHOTBIG2 = 15,  // Giant laser of the player

  BOMBE = 16,     // Bomb of the player as a wheel
  BOMBEBIG = 17,  // Player's Bomb as a Wheel with Super PowerUp

  WALKER_LASER = 18,    // Laser shot of the walker left
  WALKER_LASER2 = 228,  // Laser shot of the walker right
  SPIDER_LASER = 229,   // Laser shot of the spider boss

  CANONBALL = 19,    // Bullet of GunTower on the left
  CANONBALL2 = 230,  // Bullet of GunTower on the right

  SUCHSCHUSS = 20,           // Ceiling tower ball
  STRAIGHTSCHUSS = 253,      // Projectile directly up
  STRAIGHTSCHUSS2 = 254,     // Projectile directly down
  SPITTERBOMBESHOTLO = 255,  // Spitter bomb shot on top left
  SPITTERBOMBESHOTLM = 256,  // Spitter bomb shot left center
  SPITTERBOMBESHOTLU = 257,  // Spitter bomb shot on the lower left
  SPITTERBOMBESHOTRO = 258,  // Spitter bomb shot on the right above
  SPITTERBOMBESHOTRM = 259,  // Spitter bomb shot right center
  SPITTERBOMBESHOTRU = 260,  // Spitter bomb shot right below

  SHIELDSPAWNER = 261,   // Schield Emitter (destroys enemies as well)
  SHIELDSPAWNER2 = 262,  // Schield Emitter (destroys enemies as well)

  POWERLINE = 21,    // Powerline of the player on the left
  POWERLINE2 = 231,  // Powerline of the player on the right

  KRABBLERLASER1 = 22,  // Downward
  KRABBLERLASER2 = 23,  // To the right
  KRABBLERLASER3 = 24,  // To the left

  GRENADE = 25,    // Grenades
  SMARTBOMB = 26,  // SmartBomb

  FEUERFALLE2 = 232,         // Flame of the wall flamethrower on the right
  FEUERFALLE3 = 233,         // Flame of the wall flamethrower below
  FEUERFALLE4 = 234,         // Flame of the wall flamethrower on the left
  FEUERFALLE_LAVAMANN = 27,  // Flame of the LavaMan

  SPIDERFIRE = 235,  // Flame of the fire spider (such as search shot)
  WALKERFIRE = 263,  // Flame of the Fire Walker

  ROCKET = 28,            // Normal enemy rocket
  ROCKETSPIDER = 29,      // Rocket of the spider end boss
  ROCKETWERFER = 30,      // Rocket launcher rocket
  ARCSHOT = 31,           // Projectile flying in the bow
  TORPEDO = 32,           // Torpedo of the SchwimmWalker
  EVILSHOT = 33,          // Projectile of Evil Hurris on the right
  EVILSHOT2 = 34,         // Projectile of Evil Hurris left
  SNOWBOMB = 35,          // Snow Bomb
  SNOWBOMBSMALL = 36,     // Snow Bomb Small
  FETTESPINNESHOT = 37,   // Projectile of the large spider right
  FETTESPINNESHOT2 = 38,  // Projectile of the large spider left
  EIERBOMBE = 39,         // Egg bomb that the egg man lays
  BRATKLOPSSHOT = 40,     // Projectile of the Bratklops final boss
  DRONEBULLET = 41,       // Projectile of the drone on the right
  DRONEBULLET2 = 251,     // Projectile of the drone on the left
  GOLEMSAEULE = 42,       // Pillar of fire of the Golem
  SCHLEIMSHOT = 43,       // Search shot of the alien mouth
  LAFASSSHOT = 44,        // The barrel when it falls down
  FLUGLASER = 45,
  EISZAPFENSHOT = 46,    // Ice pins as a projectile
  BLUEBOMB = 47,         // Blue Bomb (= Ex Schneekoppe)
  SKELETORGRANATE = 48,  // Grenade from the Skeletor
  DIAMONDSHOT = 49,      // Diamonds that sweep on the Punisher
  UFOLASER = 50,         // Laser of the UFO

  ARCSHOTLEFT = 236,   // Projectile flying in the bow to the left
  ARCSHOTRIGHT = 237,  // Projectile flying in the bow to the right
  EVILROUND1 = 238,    // Evil Hurrican's radial attack
  EVILROUND2 = 239,    // Evil Hurrican's radial attack
  EVILROUND3 = 240,    // Evil Hurrican's radial attack
  EVILROUND4 = 241,    // Evil Hurrican's radial attack
  EVILROUND5 = 242,    // Evil Hurrican's radial attack
  EVILROUND6 = 243,    // Evil Hurrican's radial attack
  EVILROUND7 = 244,    // Evil Hurrican's radial attack
  EVILROUND8 = 245,    // Evil Hurrican's radial attack
  EVILROUND9 = 246,    // Evil Hurrican's radial attack
  EVILROUNDA = 247,    // Evil Hurrican's radial attack
  EVILROUNDB = 248,    // Evil Hurrican's radial attack
  EVILROUNDC = 249,    // Evil Hurrican's radial attack
  ROBOROCKET = 250,    // Rocket of the RoboMans

// Shots that are rendered additively

  FLAMME = 100,             // Flame splinter of the barrel
  PHARAOLASER = 101,        // Projectile of the Pharaoh's Head
  LASERSPIDER = 102,        // Laser of the spinning end boss
  FLAMEWALL = 103,          // Ascending wall of fire
  EVILBLITZ = 104,          // Lightning of EvilHurris
  EVILBLITZ2 = 105,         // Lightning of EvilHurris coming down
  BLITZBEAM = 106,          // Flash beam of the player
  STELZLASER = 108,         // Laser of the stilt walker
  STELZLASER2 = 109,        // Laser of the stilt walker
  PFLANZESHOT = 110,        // Projectile of the plant right
  SUCHSCHUSS2 = 111,        // Blue projectile of the Giant Wasp
  GOLEMSCHUSS = 112,        // Projectile of the Golem
  SPIDERSHOT = 113,         // Spider projectile
  SPIDERSHOTLANGSAM = 114,  // Spider projectile
  SPIDERSHOT2 = 115,        // Spider projectile
  SPIDERSHOT3 = 116,        // Spider projectile
  SPIDERSLOW = 117,         // Slow spider shot
  SPIDERLASER = 118,        // large spider laser
  FEUERFALLE = 119,         // Flame of the wall flamethrower at the top
  FIREBALL = 120,           // Mini dragon fireball
  FIREBALL_BIG = 121,       // Mini dragon fireball
  ROTZSHOT = 122,           // Rotzi balloons the things in the bow
  SKELETOR_SHOT = 123,      // Projectile from the Skeletor
  FIREBALL_BOMB = 124,      // Mini dragon fireball
  PLAYERFIRE = 125,         // The player's flame :
  ELEKTROSCHUSS = 126,      // Eletrko shot in the tube
  ELEKTROPAMPE = 127,       // Electroamp
  TURRIEXTRAWURST = 128,    // Projectile of the Golem
};

constexpr int MAX_SHOTS = 1024;  // Maximum number of shots

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Projectile class (values for a projectile)
// --------------------------------------------------------------------------------------

class ProjectileClass {
    friend class ProjectileListClass;

  private:
    bool HasGlow;                // Lights?
    bool CheckBlock;             // Do you ever check for a collision with wall?

    float xSpeed, ySpeed;        // particulate velocity
    float xAcc, yAcc;            // Acceleration of the particle
    int AnimPhase, AnimEnde;     // Current phase and final phase
    float AnimSpeed, AnimCount;  // Anim Speed and Counter
    bool BounceWalls;            // ricochet on walls?
    bool ExplodeOnImpact;        // Shots that pass through objects
    int Damage;                  // How much damage does the projectile cause
    bool DamagePlayer;           // Who gets damage? Player or enemy
    float Winkel;                // Only for spreadshots
    float Counter;               // Special counter for extra promotions
    bool OwnDraw;
    void UpdateCollisionRect();

  public:
    int ShotArt;                 // Type of projectile (see Defines)
    float xPos, yPos;            // Particle position
    float xPosOld, yPosOld;      // Old X-position

    // DKS - Constructor is now empty, destructor explicitly so.
    //      Duties of constructor have now been moved to CreateShot()
    //      and PushBlitzBeam() functions, as constructor was setting
    //      values redundantly and those functions are the only
    //      two that ultimately create projectiles.
    //      NOTE: The primary reason construction has been eliminated is to support the new
    //      pooled memory manager (see DataStructures.h), which stores an array of
    //      pre-constructed objects from which it assigns new ones.
    ProjectileClass() {}   // Constructor
    ~ProjectileClass() {}  // Destructor

    void CreateShot(float x, float y, int Art, PlayerClass *pTemp);  // Creating a certain projectile
    void Run();                                                  // Projectile animating and moving
    void Render();                                               // Projectile rendering
    void CheckCollision();                                       // Checking Collision
    void ExplodeShot();                                          // Projectile Explodes and Creates Particles
    PlayerClass *pParent;
};

// --------------------------------------------------------------------------------------
// Projectile class, Linked List that includes all shots
// --------------------------------------------------------------------------------------

class ProjectileListClass {
  public:
    struct LightSprite {
        DirectGraphicsSprite *sprite;
        float x, y;
        D3DCOLOR color;
        int width, height, frame;
        float angle;
        bool mirrored = false;
    };

  private:
    std::vector<LightSprite> lights;
    // DKS - New, very simple pooled memory manager decreases alloc/dealloc overhead: (see DataStructures.h)
#ifndef USE_NO_MEMPOOLING
    MemPool<ProjectileClass, MAX_SHOTS> projectile_pool;
#endif

  public:
    std::list<ProjectileClass*> projectiles;

    // DKS - All of these 5 sprites are no longer globals, I moved them here cleaning up big messes
    //      and fixing ambiguous orders of calls to destructors.
    DirectGraphicsSprite LaserSmoke;       // Lighting of the laser
    DirectGraphicsSprite LaserSmokeBig;    // Lighting of the giant laser
    DirectGraphicsSprite SpreadShotSmoke;  // Lighting up the Giant Spreadshot
    DirectGraphicsSprite PowerlineSmoke;   // Lights of the Powerline
    // DKS - Moved this here from being a global in a Gegner file (cleaning up big mess)
    DirectGraphicsSprite LavaFlare;  // Lights of the lava ball

    // DKS - Moved these five here from being globals in Player.cpp (same reasoning as above notes)
    DirectGraphicsSprite Blitzstrahl[4];  // Graph of the flash
    DirectGraphicsSprite Blitzflash[4];   // Graph of the lighting at flash
    DirectGraphicsSprite BlitzTexture;    // Texture on the flashes on it
    // DKS - SchussFlamme here had 4 elements originally, but only three were used, so reduced its size to 3:
    DirectGraphicsSprite SchussFlamme[3];    // Graphics for the ProjectileFlamme, for all 3 weapons
    DirectGraphicsSprite SchussFlammeFlare;  // Graphics for the lighting of the projectileflame

    ProjectileListClass();   // Constructor
    ~ProjectileListClass();  // Destructor

    // DKS - ProjectileListClass is now a static global, instead of dynamically allocated
    //      pointer, so moved the loading of sprites from its constructor to this new
    //      function:
    void LoadSprites();

    bool PushProjectile(float x, float y, int Art, PlayerClass *pTemp = nullptr);  // Add projectile "Art"
    bool PushBlitzBeam(int Size,
                       float Richtung,
                       PlayerClass *pSource);  // Add BlitzBeam (in different sizes and directions possible)

    void ClearDeadProjectiles();   // Remove all dead projectiles
    void ClearAll();               // Delete all objects
    void ClearType(int type);      // Delete all objects of a type
    int GetNumProjectiles() const; // Return number of shots
    void DoProjectiles(bool draw = true);
    void DrawProjectiles();
    LightSprite &QueueLight(DirectGraphicsSprite &sprite, float x, float y, D3DCOLOR color,
                            int size = 0, int frame = 0, float angle = 0.0f);
    void DrawLights();
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern ProjectileListClass Projectiles;
extern float WinkelUebergabe;

#endif
