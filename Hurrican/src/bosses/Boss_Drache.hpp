#ifndef _BOSS_DRACHE_HPP_
#define _BOSS_DRACHE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerDrache : public GegnerClass {
  private:
    DirectGraphicsSprite Head[2];
    DirectGraphicsSprite Hals;
    DirectGraphicsSprite Tail;
    DirectGraphicsSprite Spitze;
    DirectGraphicsSprite Leg;
    DirectGraphicsSprite Arm;

    bool seenFlyby = false;
    int Attack;          // What "negotiation"
    int mirrorOffset;    // For drawing when mirrored
    int ShotCount;
    DirectionEnum Position;
    float SmokeCount;    // For propulsion particles
    float TailSinus;     // For the wagging of the tail (not what you think now... ;)
    float HeadWinkel;    // Head alignment, always pointing at players
    float AnimWinkel;    // Arms and legs angle
    float KieferWinkel;  // Jaws can go up and down
    float HeadX, HeadY, HeadXSpeed, HeadYSpeed;
    float ShotDelay;
    float StartPosY;
    float DrawYOffset;
    float ArrowCount;
    float FlareRot;
    bool HeadLocked;     // Head is firm and does not turn to player
    bool Growl;          // Already grogged today? =

    void UpdatePose();
    void ComputeHeadWinkel();

  public:
    GegnerDrache(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;  // Draw this enemy
                             // this enemy's AI
};

#endif
