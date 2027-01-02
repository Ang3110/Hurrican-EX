#ifndef _BOSS_SKELETOR_HPP_
#define _BOSS_SKELETOR_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSkeletor : public GegnerClass {
  private:
    int ShotCount;
    int AnimOffset;
    int LastHandlung;
    float SmokeDelay;
    float ShotDelay;
    float GunWinkel;
    bool HasLaughed;
    bool DrawNow;

    void CalcGunWinkel();
    void Laugh();

  public:
    DirectGraphicsSprite Flamme;

    GegnerSkeletor(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
