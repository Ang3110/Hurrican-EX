#ifndef _TRIGGER_SWITCH_HPP_
#define _TRIGGER_SWITCH_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSwitch : public GegnerClass {
  public:
    GegnerSwitch(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
