#ifndef _GEGNER_AUGE_HPP_
#define _GEGNER_AUGE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerAuge : public GegnerClass {
  private:
    float smokedelay;

  public:
    GegnerAuge(int Wert1,
               int Wert2,  // Constructor
               bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
