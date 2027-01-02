#ifndef _BOSS_BRATKLOPS_HPP_
#define _BOSS_BRATKLOPS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerBratklops : public GegnerClass {
  private:
    int Shots;
    float ShotDelay;
    float ActionDelay;
    float FlareDelay;

  public:
    DirectGraphicsSprite *pGfx[6];  // Animations are individual
    DirectGraphicsSprite *pLaser;   // Laser graphics
    DirectGraphicsSprite *pFlare;   // Laser flares

    GegnerBratklops(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
