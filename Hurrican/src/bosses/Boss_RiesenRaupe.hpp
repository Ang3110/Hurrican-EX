#ifndef _BOSS_RIESENRAUPE_HPP_
#define _BOSS_RIESENRAUPE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRiesenRaupe : public GegnerClass {
  private:
    int ShotCount;

  public:
    GegnerRiesenRaupe(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
