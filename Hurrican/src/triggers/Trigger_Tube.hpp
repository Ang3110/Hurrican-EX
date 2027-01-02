#ifndef _TRIGGER_TUBE_H
#define _TRIGGER_TUBE_H

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerTube : public GegnerClass {
  private:
    float SinOff;

  public:
    GegnerTube(int Wert1,
               int Wert2,  // Constructor
               bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Drawing
};

#endif
