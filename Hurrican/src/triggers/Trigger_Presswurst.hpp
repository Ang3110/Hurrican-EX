#ifndef _TRIGGER_PRESSWURST_HPP_
#define _TRIGGER_PRESSWURST_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPresswurst : public GegnerClass {
  private:
    float oldy;
    float SmokeCount;

  public:
    GegnerPresswurst(int Wert1,
                     int Wert2,  // Constructor
                     bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
};

#endif
