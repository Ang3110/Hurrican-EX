#ifndef _GEGNER_SNOWBOMB_H
#define _GEGNER_SNOWBOMB_H

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSnowBomb : public GegnerClass {
  public:
    GegnerSnowBomb(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
