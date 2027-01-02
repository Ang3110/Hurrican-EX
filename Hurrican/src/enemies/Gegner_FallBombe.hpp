#ifndef _GEGNER_FALLBOMBE_HPP_
#define _GEGNER_FALLBOMBE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerFallBombe : public GegnerClass {
  private:
    float SmokeDelay;

  public:
    GegnerFallBombe(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
