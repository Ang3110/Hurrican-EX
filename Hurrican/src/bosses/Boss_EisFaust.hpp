#ifndef _BOSS_EISFAUST_HPP_
#define _BOSS_EISFAUST_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerEisFaust : public GegnerClass {
  public:
    GegnerEisFaust(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
