#ifndef _GEGNER_ROBOMAN1_HPP_
#define _GEGNER_ROBOMAN1_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRoboMan1 : public GegnerClass {
  private:
    float ShotCount;   // Projectile Delay
    float SmokeCount;  // Smoke delay

  public:
    GegnerRoboMan1(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
