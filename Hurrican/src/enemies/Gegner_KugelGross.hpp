#ifndef _GEGNER_KUGELGROSS_HPP_
#define _GEGNER_KUGELGROSS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerKugelGross : public GegnerClass {
  public:
    GegnerKugelGross(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
