#ifndef _GEGNER_SCHABE_HPP_
#define _GEGNER_SCHABE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchabe : public GegnerClass {
  private:
    float winkel;
    float ShotDelay;
    bool mirror;

  public:
    GegnerSchabe(int Wert1, int Wert2, bool Light);  // Constructor
    void GegnerExplode() override;                   // Handle the enemy explosion
    void DoKI() override;                            // Update movement using
    void DoDraw() override;                          // Enemies individually render their own small AI move
};

#endif
