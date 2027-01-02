#ifndef _TRIGGER_FLOATING3_HPP_
#define _TRIGGER_FLOATING3_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerFloating3 : public GegnerClass {
  private:
    float winkel;
    float drehdir;
    float turncount;

  public:
    GegnerFloating3(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update enemies
    void DoDraw() override;         // Own Draw Routine
};

#endif
