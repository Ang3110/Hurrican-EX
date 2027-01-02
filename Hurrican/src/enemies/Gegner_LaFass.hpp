#ifndef _GEGNER_LAFASS_HPP_
#define _GEGNER_LAFASS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLaFass : public GegnerClass {
  public:
    GegnerLaFass(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
