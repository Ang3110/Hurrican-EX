#ifndef _GEGNER_SWIMWALKER_H
#define _GEGNER_SWIMWALKER_H

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerSwimWalker : public GegnerClass {
  public:
    GegnerSwimWalker(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
