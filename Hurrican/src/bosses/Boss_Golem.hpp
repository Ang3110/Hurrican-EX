#ifndef _BOSS_GOLEM_HPP_
#define _BOSS_GOLEM_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

enum class ArmState {
  HEBEN,
  SENKEN,
  SENKEN2,
  UEBERKOPF,
  WERFEN
};

class GegnerGolem : public GegnerClass {
  private:
    DirectGraphicsSprite arm[2];
    DirectGraphicsSprite load;
    ArmState state2;
    int StoneCount;
    int last;
    float Wackel;
    float WackelDir;
    float rotarm1;
    float rotarm2;
    float yoff;
    float ShotDelay;
    float count;

  public:
    GegnerGolem(int Wert1,
                int Wert2,  // Constructor
                bool Light);
    float WinkelToPlayer();
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
    void Wackeln();
    bool GoToZero(float &Value, float speed = 0.1f);
    // Wiggle while walking
};

#endif
