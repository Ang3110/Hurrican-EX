#ifndef _TRIGGER_SPIKELIFT_HPP_
#define _TRIGGER_SPIKELIFT_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSpikelift : public GegnerClass {
  private:
    float oldypos;

  public:
    GegnerSpikelift(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Gegner individuell mit seiner // this enemy's AI
    void DoDraw() override;         // Own Draw Routine
};

#endif
