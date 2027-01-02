#ifndef _GEGNER_JAEGER_HPP_
#define _GEGNER_JAEGER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerJaeger : public GegnerClass {
  private:
    float smokeDelay;

  public:
    GegnerJaeger(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
