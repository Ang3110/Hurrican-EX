#ifndef _GEGNER_STACHELBEERE_HPP_
#define _GEGNER_STACHELBEERE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerStachelbeere : public GegnerClass {
  private:
    int ShotCount;
    float RollCount;

  public:
    GegnerStachelbeere(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;
};

#endif
