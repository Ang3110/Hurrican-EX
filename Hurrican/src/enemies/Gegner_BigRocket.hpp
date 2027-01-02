#ifndef _GEGNER_BIGROCKET_HPP_
#define _GEGNER_BIGROCKET_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerBigRocket : public GegnerClass {
  private:
    float smokedelay;

  public:
    GegnerBigRocket(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
