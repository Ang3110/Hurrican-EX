#ifndef _GEGNER_SKIWALKER_HPP_
#define _GEGNER_SKIWALKER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSkiWalker : public GegnerClass {
  private:
    float ShotDelay;

  public:
    GegnerSkiWalker(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
