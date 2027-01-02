#ifndef _TRIGGER_SHOOTBUTTON_HPP_
#define _TRIGGER_SHOOTBUTTON_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerShootButton : public GegnerClass {
  private:
    GegnerClass *pPlattForm;  // Pointer to the platform that drives the button
    float SmokeCount;         // Anti-emitting flame

  public:
    GegnerShootButton(GegnerClass *Plattform);  // Constructor
    void GegnerExplode() override;                   // Handle the enemy explosion
    void DoKI() override;                            // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
