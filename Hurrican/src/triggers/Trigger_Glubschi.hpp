#ifndef _TRIGGER_GLUBSCHI_HPP_
#define _TRIGGER_GLUBSCHI_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerGlubschi : public GegnerClass {
  private:
    float rotspeed;
    float rot;

  public:
    GegnerGlubschi(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
