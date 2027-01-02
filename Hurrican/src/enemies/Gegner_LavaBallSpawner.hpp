#ifndef _GEGNER_LAVABALLSPAWNER_HPP_
#define _GEGNER_LAVABALLSPAWNER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLavaBallSpawner : public GegnerClass {
  private:
    float Delay;

  public:
    GegnerLavaBallSpawner(int Wert1,
                          int Wert2,  // Constructor
                          bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
