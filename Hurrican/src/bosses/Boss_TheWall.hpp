#ifndef _BOSS_THEWALL_HPP_
#define _BOSS_THEWALL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerTheWall : public GegnerClass {
  private:
    int ShotCount;
    int HeartAnim;
    int CountOpen;
    float ShotDelay;
    float SmokeDelay;  // Smoke counters
    float KringelWinkel;
    float HeartBeat;
    float DoorOffset;
    float DoorCount;
    float OldEnergy;
    float SkullEnergy;
    float VorneX, VorneY;
    float Laughing;
    float dummy;
    float SkullShotDelay;

    void ReturnSkull();

    DirectGraphicsSprite Vorne;
    DirectGraphicsSprite Tuer;
    DirectGraphicsSprite Rahmen;
    DirectGraphicsSprite Kringel[2];
    DirectGraphicsSprite Brain;

  public:
    GegnerTheWall(int Wert1, int Wert2, bool Light);

    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
    void NeueAktion();
};

#endif
