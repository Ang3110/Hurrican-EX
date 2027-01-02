#ifndef _GEGNER_LAVABALL_HPP_
#define _GEGNER_LAVABALL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLavaBall : public GegnerClass {
  private:
    float yStart;
    float SmokeDelay, FlareDelay;
    bool InLava;

  public:
    GegnerLavaBall(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Own Drawroutine
};

#endif
