#ifndef _GEGNER_ROTZPOTT_HPP_
#define _GEGNER_ROTZPOTT_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRotzpott : public GegnerClass {
  private:
    float GunWinkel;
    float ShotDelay;
    float NewWinkel;

  public:
    GegnerRotzpott(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Own Drawroutine
    void CalcKnarreWinkel();
};

#endif
