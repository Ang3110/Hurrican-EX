#ifndef _GEGNER_PUNISHER_HPP_
#define _GEGNER_PUNISHER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPunisher : public GegnerClass {
  private:
    float alpha;
    float ShotDelay;

  public:
    GegnerPunisher(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void FollowPlayer();            // Players follow
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
    void Vanish();
};

#endif
