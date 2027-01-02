#ifndef _BOSS_EVILHURRI_HPP_
#define _BOSS_EVILHURRI_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerEvilHurri : public GegnerClass {
  private:
    DirectionEnum BlinkDirection;  // Animation phase of the legs
    float BlinkWert;       // Y-offset of the body
    float ActionDelay;     // Wait

  public:
    GegnerEvilHurri(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
