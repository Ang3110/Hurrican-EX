#ifndef _TRIGGER_COLUMN2_HPP_
#define _TRIGGER_COLUMN2_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerColumn2 : public GegnerClass {
  private:
    float FallSpeed;
    float FallValue;

  public:
    GegnerColumn2(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
