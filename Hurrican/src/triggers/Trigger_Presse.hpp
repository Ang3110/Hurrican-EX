#ifndef _TRIGGER_PRESSE_HPP_
#define _TRIGGER_PRESSE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPresse : public GegnerClass {
  public:
    GegnerPresse(int Wert1,
                 int Wert2,  // Constructor
                 bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
