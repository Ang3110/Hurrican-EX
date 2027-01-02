#ifndef _TRIGGER_SCHLEUSEV_HPP_
#define _TRIGGER_SCHLEUSEV_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchleuseV : public GegnerClass {
  public:
    GegnerSchleuseV(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
