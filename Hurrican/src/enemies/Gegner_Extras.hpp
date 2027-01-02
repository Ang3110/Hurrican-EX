#ifndef _GEGNER_EXTRAS_HPP_
#define _GEGNER_EXTRAS_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerExtras : public GegnerClass {
  public:
    GegnerExtras(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
