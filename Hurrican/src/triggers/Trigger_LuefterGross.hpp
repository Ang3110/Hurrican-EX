#ifndef _TRIGGER_LUEFTERGROSS_HPP_
#define _TRIGGER_LUEFTERGROSS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLuefterGross : public GegnerClass {
  public:
    GegnerLuefterGross(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
