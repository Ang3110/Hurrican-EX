#ifndef _GEGNER_STARBIG_HPP_
#define _GEGNER_STARBIG_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerStarBig : public GegnerClass {
  private:
    int ShotCount;

  public:
    GegnerStarBig(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
