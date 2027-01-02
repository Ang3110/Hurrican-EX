#ifndef _GEGNER_KRABBLERRECHTS_HPP_
#define _GEGNER_KRABBLERRECHTS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerKrabblerRechts : public GegnerClass {
  private:
    float ShotDelay;  // Delay between shots

  public:
    GegnerKrabblerRechts(int Wert1,
                         int Wert2,  // Constructor
                         bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
};

#endif
