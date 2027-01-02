#ifndef _BOSS_RIESENWESPE_HPP_
#define _BOSS_RIESENWESPE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRiesenWasp : public GegnerClass {
  private:
    float ShotDelay;

  public:
    GegnerRiesenWasp(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
