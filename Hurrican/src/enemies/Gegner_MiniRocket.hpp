#ifndef _GEGNER_MINIROCKET_HPP_
#define _GEGNER_MINIROCKET_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerMiniRocket : public GegnerClass {
  private:
    float SmokeDelay;
    float FlareSin;
    float rot;

  public:
    GegnerMiniRocket(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    void DoDraw() override;         // Enemies individually render their own small AI move
};

#endif
