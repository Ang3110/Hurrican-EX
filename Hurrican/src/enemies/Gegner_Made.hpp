#ifndef _GEGNER_MADE_HPP_
#define _GEGNER_MADE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerMade : public GegnerClass {
  private:
    float movesin;

  public:
    GegnerMade(int Wert1,
               int Wert2,  // Constructor
               bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Move enemies individually with their AI
    void DoDraw() override;         // Own draw routine
};

#endif
