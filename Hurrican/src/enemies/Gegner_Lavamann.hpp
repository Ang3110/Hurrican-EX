#ifndef _GEGNER_LAVAMANN_H
#define _GEGNER_LAVAMANN_H

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLavamann : public GegnerClass {
  private:
    float FlameCount;

  public:
    GegnerLavamann(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
