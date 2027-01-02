#ifndef _GEGNER_WALKER_H
#define _GEGNER_WALKER_H

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerWalker : public GegnerClass {
  private:
    float ShotDelay;

  public:
    GegnerWalker(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
