#ifndef _GEGNER_ROBORAUPE_HPP_
#define _GEGNER_ROBORAUPE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRoboRaupe : public GegnerClass {
  public:
    GegnerRoboRaupe(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
