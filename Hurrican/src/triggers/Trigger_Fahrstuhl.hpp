#ifndef _TRIGGER_FAHRSTUHL_HPP_
#define _TRIGGER_FAHRSTUHL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerFahrstuhl : public GegnerClass {
  private:
    float new_ySpeed;

  public:
    GegnerFahrstuhl(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
