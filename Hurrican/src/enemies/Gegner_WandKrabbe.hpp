#ifndef _GEGNER_WANDKRABBE_HPP_
#define _GEGNER_WANDKRABBE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerWandKrabbe : public GegnerClass {
  private:
    DirectionEnum lastPlayerAction;
    PlayerClass *rider = nullptr;
    int halfTurns = 0;
    float rot;

  public:
    GegnerWandKrabbe(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
