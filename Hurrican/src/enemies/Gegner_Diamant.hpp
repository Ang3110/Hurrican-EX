#ifndef _GEGNER_DIAMANT_H
#define _GEGNER_DIAMANT_H

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerDiamant : public GegnerClass {
  public:
    GegnerDiamant(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
