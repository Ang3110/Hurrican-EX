#ifndef _GEGNER_REITFLUGSACK_HPP_
#define _GEGNER_REITFLUGSACK_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerReitFlugsack : public GegnerClass {
  private:
    float ShotCount;   // Projectile Delay
    float SmokeCount;  // Smoke delay
    float ArrowCount;

  public:
    GegnerReitFlugsack(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;
};

#endif
