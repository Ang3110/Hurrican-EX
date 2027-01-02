#ifndef _GEGNER_SIDEROCKET_HPP_
#define _GEGNER_SIDEROCKET_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSideRocket : public GegnerClass {
  public:
    GegnerSideRocket(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
