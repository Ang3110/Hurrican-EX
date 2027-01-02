#ifndef _GEGNER_MUTANT_H
#define _GEGNER_MUTANT_H

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerMutant : public GegnerClass {
  private:
    float zRot;
    float JumpDelay;

  public:
    GegnerMutant(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
