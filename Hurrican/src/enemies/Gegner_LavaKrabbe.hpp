#ifndef _GEGNER_LAVAKRABBE_HPP_
#define _GEGNER_LAVAKRABBE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLavaKrabbe : public GegnerClass {
  private:
    float zPos;  // zPos since the crab comes from the background

  public:
    GegnerLavaKrabbe(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
