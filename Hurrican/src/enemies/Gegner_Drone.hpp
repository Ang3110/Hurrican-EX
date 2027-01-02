#ifndef _GEGNER_DRONE_HPP_
#define _GEGNER_DRONE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerDrone : public GegnerClass {
  private:
    int ShotCount;      // How many shots?
    float ShotDelay;    // Time interval between shots
    float ActionDelay;  // Time interval until the next salvo

  public:
    GegnerDrone(int Wert1,
                int Wert2,  // Constructor
                bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
