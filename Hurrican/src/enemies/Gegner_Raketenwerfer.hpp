#ifndef _GEGNER_RAKETENWERFER_HPP_
#define _GEGNER_RAKETENWERFER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRaketenwerfer : public GegnerClass {
  public:
    GegnerRaketenwerfer(int Wert1,
                        int Wert2,  // Constructor
                        bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
