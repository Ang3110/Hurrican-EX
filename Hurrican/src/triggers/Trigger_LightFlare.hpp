#ifndef _TRIGGER_LIGHTFLARE_HPP_
#define _TRIGGER_LIGHTFLARE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLightFlare : public GegnerClass {
  private:
    int r, g, b;
    float rot;
    float rotspeed;
    float Alpha;

  public:
    GegnerLightFlare(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
