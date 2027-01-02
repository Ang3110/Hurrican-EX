#ifndef _GEGNER_FIESEDRONE_HPP_
#define _GEGNER_FIESEDRONE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerFieseDrone : public GegnerClass {
  private:
    float ShotDelay;
    float SmokeDelay;

  public:
    GegnerFieseDrone(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
