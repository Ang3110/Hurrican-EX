#ifndef _GEGNER_DECKENKRABBE_HPP_
#define _GEGNER_DECKENKRABBE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerDeckenKrabbe : public GegnerClass {
  private:
    float zRot;    // Rotation
    float zSpeed;  // Rotary speed

  public:
    GegnerDeckenKrabbe(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
