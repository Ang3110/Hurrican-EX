#ifndef _GEGNER_CLIMBER_HPP_
#define _GEGNER_CLIMBER_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerClimber : public GegnerClass {
  private:
    float rot;
    float shotdelay;
    float rotspeed;

  public:
    GegnerClimber(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
