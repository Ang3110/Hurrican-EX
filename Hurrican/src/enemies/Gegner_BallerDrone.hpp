#ifndef _GEGNER_BALLERDRONE_HPP_
#define _GEGNER_BALLERDRONE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerBallerdrone : public GegnerClass {
  private:
    float shotdelay;

  public:
    GegnerBallerdrone(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;
};

#endif
