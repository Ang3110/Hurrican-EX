#ifndef _TRIGGER_PLATTFORM_HPP_
#define _TRIGGER_PLATTFORM_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPlattform : public GegnerClass {
  public:
    GegnerPlattform(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
