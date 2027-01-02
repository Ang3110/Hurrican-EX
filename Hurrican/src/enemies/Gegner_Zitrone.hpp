#ifndef _GEGNER_ZITRONE_HPP_
#define _GEGNER_ZITRONE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerZitrone : public GegnerClass {
  private:
    float SmokeDelay;
    float WackelOffset;
    float KnarreWinkel;
    float FollowCount;
    float NewX, NewY;
    float ShotDelay;

  public:
    GegnerZitrone(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Own Draw Routine
    void CalcKnarreWinkel();
};

#endif
