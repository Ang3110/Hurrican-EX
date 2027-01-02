#ifndef _GEGNER_FIRESPIRDER_HPP_
#define _GEGNER_FIRESPIRDER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerFireSpider : public GegnerClass {
  private:
    float rot;
    float shotdelay;

  public:
    GegnerFireSpider(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
