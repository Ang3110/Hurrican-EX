#ifndef _GEGNER_SCHNEEKOPPE_HPP_
#define _GEGNER_SCHNEEKOPPE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchneekoppe : public GegnerClass {
  private:
    bool isHit;

  public:
    GegnerSchneekoppe(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Own draw function
};

#endif
