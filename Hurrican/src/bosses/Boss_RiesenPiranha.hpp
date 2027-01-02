#ifndef _BOSS_RIESENPIRANHA_HPP_
#define _BOSS_RIESENPIRANHA_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRiesenPiranha : public GegnerClass {
  public:
    float ShotDelay;  // Delay between shots

    GegnerRiesenPiranha(int Wert1,
                        int Wert2,  // Constructor
                        bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
