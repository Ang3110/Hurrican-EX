// File : Gegner.hpp

// --------------------------------------------------------------------------------------
//
// Hurrican enemies
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _GEGNERCLASS_HPP_
#define _GEGNERCLASS_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "SDL_port.hpp"
#include "DX8Sprite.hpp"

#include <list>
#include <memory>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

enum class DirectionEnum {
    RECHTS = 1,
    LINKS  = -1
};

namespace Direction {

constexpr auto asInt(DirectionEnum dir) noexcept {
    return static_cast<typename std::underlying_type<DirectionEnum>::type>(dir);
}

constexpr auto invert(DirectionEnum dir) noexcept {
    return static_cast<DirectionEnum>(static_cast<typename std::underlying_type<DirectionEnum>::type>(dir) * -1);
}

}

class PlayerClass;
enum class CoopGateSide;

// --------------------------------------------------------------------------------------
// Enemy class (values for an enemy)
// --------------------------------------------------------------------------------------

// DKS - TODO: Reduce size of member vars where appropriate
class GegnerClass {
  protected:            // Protected by derivation
    int AnimStart;      // First animation phase
    DirectionEnum BlickRichtung;  // Left or Right:
    float TurnCount;
    bool ChangeLight;   // Accept the light of the level?
    bool AdvanceDrawEffects = true;
    bool DrawnInFirstView = false;
    bool FollowsGameplayView() const;
    RECT_struct DrawBounds() const;
    PlayerClass *VisibleSplitTarget() const;
    void Activate();
    void ShakeAtCenter(float strength) const;
    PlayerClass *firstAttacker = nullptr;
    int waitingPlayer = -1;
    CoopGateSide entranceSide{};
    float entranceLimit = 0.0f;
    bool CoopArenaReady();
    void UpdateTileContacts(bool groundMovement = false);

  public:
    PlayerClass *pAim;                        // Player to attack
    int HitSound;                             // Metal = 0, Organic = 1
    int LastAction;                           // Last attack (so that bosses don’t always do the same thing)
    int AnimPhase, AnimEnde;                  // Current phase and final phase
    int Handlung;                             // Current "action" of the enemy
    int GegnerArt;                            // Type of enemy (see Defines)
    int Value1, Value2;                       // Trigger values
    uint32_t blocku, blocko, blockl, blockr;  // Block left right above and below the enemy
    float AnimSpeed, AnimCount;               // Anim Speed and Counter
    float xPos, yPos;                         // Enemy position
    float xPosOld, yPosOld;                   // Enemy position
    float xSpeed, ySpeed;                     // Speed of the enemy
    float xAcc, yAcc;                         // Acceleration of the enemy
    float DamageTaken;                        // How long red after hit
    float Energy;                             // Energy of the enemy
    float TimeToChange;                       // Change pAim :
    bool AlreadyDrawn;
    bool Active;                              // Are enemies active at all?
    bool Destroyable;                         // Is it breakable? :
    bool TestBlock;                           // Testing on block with the wall?
    bool OwnDraw;                             // Does your own draw routine function in the AI?
    bool DontMove;                            // Does the enemy have to be moved?
    bool ForceLight;                          // Enemies will definitely be "lit" by Level?
    bool BackGround;                          // Render enemies first, since background graphics belong? (e.g. fan)

    GegnerClass();                                           // Constructor
    virtual ~GegnerClass();                                  // Destructor
    virtual void GegnerExplode();                            // Handle the enemy explosion
    virtual void DoKI() {}                                   // Moving enemies individually
    virtual void DoDraw() {}                                 // Render enemies individually (only for some)
    bool Run();                                              // Move enemies, check etc.
    void Render(bool secondView = false);
    int PlayerAbstand(bool both = false) const;                     // Distance to return enemies/players
    int PlayerAbstandHoriz(PlayerClass *pTarget = nullptr) const;   // Horizontal distance only
    int PlayerAbstandVert(PlayerClass *pTarget = nullptr) const;    // Vertical distance only
    void TestDamagePlayers(float dam, bool detroy = false);  // Players injured?
    void RegisterHit(PlayerClass *source);
    PlayerClass *PlattformTest(RECT_struct rect);                           // Is the player standing on the enemy?
    void Wegschieben(RECT_struct rect, float dam);                  // Enemy pushes players aside
    void SimpleAnimation(bool backward = false);             // Simple animation (loop)
    void TurnonWall();                                       // Turning around on the wall?
    bool TurnonShot();                                       // Turn around when shot.
    bool IsOnScreen() const;
    bool IsOnScreen(float left, float right, int height) const;
};

// --------------------------------------------------------------------------------------
// Enemy Class, Linked List that includes all enemies
// --------------------------------------------------------------------------------------

class GegnerListClass {
  public:
    // DKS - Moved these three here, they used to be dynamic globals in Gegner_Helper.cpp:
    //      (Moved so they would always get destructed in a place we had control over)
    DirectGraphicsSprite DroneFlame;  // Flame of the Drone
    DirectGraphicsSprite DroneGun;    // Flame of lemon

    std::list<std::unique_ptr<GegnerClass>> enemies;

    // DKS - GegnerListClass is now a static global, instead of dynamically allocated
    //      pointer, so moved the loading of sprites from its constructor to this new
    //      function:
    void LoadSprites();

    GegnerClass* PushGegner(
                    float x,
                    float y,
                    int Art,  // Add enemy "art"
                    int Value1,
                    int Value2,
                    bool Light,
                    bool atEnd = true);
    void ClearAll();                  // Delete all enemies
    int GetNumGegner() const;         // Return the number of enemies
    void RunAll();                    // Animate all enemies of the list
    enum class DrawLayer { Background, Actors, Terrain, Bridge };
    void RenderLayer(DrawLayer layer, bool secondView = false);
    void DamageEnemiesonScreen(float x,
                               float y,  // All enemies wounded starting from point x/y (grenade)
                               int MaxDamage);
};

#endif
