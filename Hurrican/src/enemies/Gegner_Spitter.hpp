#ifndef _GEGNER_SPITTER_H
#define _GEGNER_SPITTER_H

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSpitter : public GegnerClass {
  public:
    GegnerSpitter(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
