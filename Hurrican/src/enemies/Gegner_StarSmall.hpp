#ifndef _GEGNER_STARSMALL_HPP_
#define _GEGNER_STARSMALL_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerStarSmall : public GegnerClass {
  public:
    GegnerStarSmall(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
