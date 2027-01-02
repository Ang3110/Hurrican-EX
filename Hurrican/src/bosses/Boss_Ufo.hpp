#ifndef _BOSS_UFO_HPP_
#define _BOSS_UFO_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerUfo : public GegnerClass {
  private:
    float ShotDelay;    // Delay between shots
    float ActionDelay;  // How long is the current action carried out
    float SmokeDelay;

  public:
    GegnerUfo(int Wert1,
              int Wert2,  // Constructor
              bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;
};

#endif
