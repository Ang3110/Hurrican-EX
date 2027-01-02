#ifndef _GEGNER_SCHIENENVIECH_HPP_
#define _GEGNER_SCHIENENVIECH_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchienenViech : public GegnerClass {
  public:
    GegnerSchienenViech(int Wert1,
                        int Wert2,  // Constructor
                        bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Moving enemies individually with AI
    void DoDraw() override;         // Own draw function
};

#endif
