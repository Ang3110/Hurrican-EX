#ifndef _TRIGGER_MUSHROOM_HPP_
#define _TRIGGER_MUSHROOM_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerMushroom : public GegnerClass {
  private:
    float ySize;
    float yCount;
    float count;

  public:
    GegnerMushroom(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
    void DoDraw() override;
    void PlayerJumps(PlayerClass *pPlayer);
};

#endif
