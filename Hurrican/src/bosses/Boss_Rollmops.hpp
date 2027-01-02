#ifndef _BOSS_ROLLMOPS_HPP_
#define _BOSS_ROLLMOPS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Kettenglied.hpp"
#include "enemies/Gegner_Stuff.hpp"

#define NUM_KETTENGLIEDER 20

class GegnerRollmops : public GegnerClass {
  private:
    DirectGraphicsSprite Rollen;
    DirectGraphicsSprite Aufklappen;
    DirectGraphicsSprite Gun;

    GegnerKettenglied *pKettenTeile[NUM_KETTENGLIEDER];

    float GunWinkel;
    float SmokeCount;  // For propulsion particles
    float ShotDelay;
    float ShotCount;
    float HookX, HookY;
    float Schwung, SchwungDir;
    float Delay;
    float HitsToTake;

    void NeueAktion();
    void GunAusfahren(bool Auf);
    void Abhopsen(float mul = -0.6f);
    void CalcGunWinkel();
    void RoundShot(bool single);

  public:
    GegnerRollmops(int Wert1,
                   int Wert2,  // Constructor
                   bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
