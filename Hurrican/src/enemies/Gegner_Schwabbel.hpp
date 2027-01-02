#ifndef _GEGNER_SCHWABBEL_HPP_
#define _GEGNER_SCHWABBEL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchwabbel : public GegnerClass {
  private:
    float shotdelay;

  public:
    GegnerSchwabbel(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
