#ifndef _GEGNER_WASSERMINE_HPP_
#define _GEGNER_WASSERMINE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerWasserMine : public GegnerClass {
  public:
    GegnerWasserMine(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
