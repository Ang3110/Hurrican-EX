#ifndef _GEGNER_BROCKELROCK_H
#define _GEGNER_BROCKELROCK_H

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerBrockelRock : public GegnerClass {
  public:
    GegnerBrockelRock(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
