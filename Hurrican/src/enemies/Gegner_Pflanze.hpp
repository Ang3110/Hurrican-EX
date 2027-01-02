#ifndef _GEGNER_PFLANZE_HPP_
#define _GEGNER_PFLANZE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPflanze : public GegnerClass {
  public:
    GegnerPflanze(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
