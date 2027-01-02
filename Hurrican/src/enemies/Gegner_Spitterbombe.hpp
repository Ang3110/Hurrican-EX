#ifndef _GEGNER_SPITTERBOMBE_HPP_
#define _GEGNER_SPITTERBOMBE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSpitterbombe : public GegnerClass {
  public:
    GegnerSpitterbombe(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
