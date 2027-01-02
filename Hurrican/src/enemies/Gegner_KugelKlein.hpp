#ifndef _GEGNER_KUGELKLEIN_HPP_
#define _GEGNER_KUGELKLEIN_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerKugelKlein : public GegnerClass {
  public:
    GegnerKugelKlein(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
