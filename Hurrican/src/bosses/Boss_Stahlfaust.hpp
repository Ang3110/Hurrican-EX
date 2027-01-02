#ifndef _BOSS_STAHLFAUST_HPP_
#define _BOSS_STAHLFAUST_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerStahlfaust : public GegnerClass {
  private:
    float SmokeDelay;

  public:
    GegnerStahlfaust(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
