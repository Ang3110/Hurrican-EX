#ifndef _GEGNER_KETTENGLIED_H
#define _GEGNER_KETTENGLIED_H

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerKettenglied : public GegnerClass {
  public:
    GegnerClass *pParent;

    GegnerKettenglied(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Own Drawroutine
};

#endif
