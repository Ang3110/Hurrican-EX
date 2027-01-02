#ifndef _TRIGGER_SHOOTPLATTFORM_HPP_
#define _TRIGGER_SHOOTPLATTFORM_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerShootPlattform : public GegnerClass {
  private:
    GegnerClass *pButton;  // Pointer to the button that drives the platform

  public:
    GegnerShootPlattform(int Wert1,
                         int Wert2,  // Constructor
                         bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
