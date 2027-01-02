#ifndef _GEGNER_FETTESPINNE_HPP_
#define _GEGNER_FETTESPINNE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerFetteSpinne : public GegnerClass {
  private:
    float ShotDelay;
    int WalkState;  // 0 == below, 1 == on the ceiling

  public:
    GegnerFetteSpinne(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
