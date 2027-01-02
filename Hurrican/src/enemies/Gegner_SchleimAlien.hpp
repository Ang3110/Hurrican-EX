#ifndef _GEGNER_SCHLEIMALIEN_HPP_
#define _GEGNER_SCHLEIMALIEN_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchleimAlien : public GegnerClass {
  private:
    float Size;

  public:
    GegnerSchleimAlien(int Wert1, int Wert2, bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
