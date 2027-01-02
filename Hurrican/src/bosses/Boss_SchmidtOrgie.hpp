#ifndef _BOSS_SCHMIDTORGIE_HPP_
#define _BOSS_SCHMIDTORGIE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchmidtOrgie : public GegnerClass {
  private:
    float ActionCounter;

  public:
    GegnerSchmidtOrgie(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
