#ifndef _GEGNER_MINIDRAGON_HPP_
#define _GEGNER_MINIDRAGON_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerMiniDragon : public GegnerClass {
  private:
    int Segments;
    float NewX, NewY;
    float OldX, OldY;
    float ShotDelay;

  public:
    GegnerMiniDragon(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
    void GegnerExplode() override;  // Handle the enemy explosion
};

#endif
