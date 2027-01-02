#ifndef _BOSS_PHARAOKOPF_HPP_
#define _BOSS_PHARAOKOPF_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

#define BORDER 25
#define BORDER2 20

class GegnerPharaoKopf : public GegnerClass {
  public:
    GegnerPharaoKopf(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using

    bool Links();
    bool Rechts();
    bool Unten();
    bool Oben();
    // this enemy's AI
};

#endif
