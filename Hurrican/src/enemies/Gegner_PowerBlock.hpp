#ifndef _GEGNER_POWERBLOCK_HPP_
#define _GEGNER_POWERBLOCK_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPowerBlock : public GegnerClass {
  public:
    // Note the type of extra
    // If the type == 0, extras are spawned by chance
    int ExtraType;

  private:
    // Maximum "Number of Players" Weapons to spawn Powerup
    int WeaponSpawned;
    bool AlreadySpawned[16];

  public:
    GegnerPowerBlock(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
