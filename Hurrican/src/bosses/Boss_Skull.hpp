#ifndef _BOSS_SKULL_HPP_
#define _BOSS_SKULL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSkull : public GegnerClass {
  private:
    GegnerClass *pMachine;
    int ShotCount;
    float mxPos, myPos;  // Coordinates of the boss machine
    float SmokeDelay;
    float ShotDelay;
    float Disappear;

  public:
    GegnerSkull(int Wert1,
                int Wert2,  // Constructor
                bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
