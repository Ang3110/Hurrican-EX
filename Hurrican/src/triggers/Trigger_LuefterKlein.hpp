#ifndef _TRIGGER_LUEFTERKLEIN_HPP_
#define _TRIGGER_LUEFTERKLEIN_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerLuefterKlein : public GegnerClass {
  public:
    GegnerLuefterKlein(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
