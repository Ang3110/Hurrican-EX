#ifndef _GEGNER_SCHLEIMMAUL_HPP_
#define _GEGNER_SCHLEIMMAUL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchleimMaul : public GegnerClass {
  private:
    float SpawnCount;
    float ShotDelay;
    GegnerClass *pChildren[10];

  public:
    GegnerSchleimMaul(float x, float y, int Wert1, int Wert2, bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
