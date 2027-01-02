#ifndef _BOSS_BIGFISH_HPP_
#define _BOSS_BIGFISH_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerBigFish : public GegnerClass {
  private:
    int ShotCount;
    float MaulWinkel;
    float SinOff;
    float NewX, NewY;
    float rotz;
    float KugelCount;
    bool Moving;  // Is the fish moving?
    DirectGraphicsSprite Maul;
    DirectGraphicsSprite FlosseKlein;
    DirectGraphicsSprite FlosseGross;
    DirectGraphicsSprite FlosseOben;
    DirectGraphicsSprite FlosseUnten;

  public:
    GegnerBigFish(int Wert1,
                  int Wert2,  // Constructor
                  bool Light);
    void NewAction();
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update enemies
    void DoDraw() override;  // Draw this enemy
    void MoveTo(float x, float y);
    void DoMove();
};

#endif
