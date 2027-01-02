#ifndef _GEGNER_FLEDERMAUS_HPP_
#define _GEGNER_FLEDERMAUS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerFledermaus : public GegnerClass {
  public:
    GegnerFledermaus(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
