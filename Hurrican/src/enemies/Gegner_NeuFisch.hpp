#ifndef _GEGNER_NEUFISCH_HPP_
#define _GEGNER_NEUFISCH_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerNeuFisch : public GegnerClass {
  private:
    PlayerClass *pFest;
    float MoveSpeed;

  public:
    GegnerNeuFisch(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
