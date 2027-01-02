#ifndef _BOSS_SCHNEEKOENIG_HPP_
#define _BOSS_SCHNEEKOENIG_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchneeKoenig : public GegnerClass {
  private:
    int ShotCount;
    int SpezialAktion;
    int Action;
    float ySave;
    float LastEnergy;
    float SmokeDelay;  // Smoke counters
    float yOffset;
    float KnarreWinkel;
    float KnarreY;
    float ShotDelay;
    float WackelAnim;
    float WackelCount;
    float GunSlide;
    bool DrawNow;

    DirectGraphicsSprite Knarre;
    DirectGraphicsSprite Laser;

    float WinkelToPlayer();
    void RenderLaser();

  public:
    GegnerSchneeKoenig(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
    void NextAction(int NewAction = -1);
};

#endif
