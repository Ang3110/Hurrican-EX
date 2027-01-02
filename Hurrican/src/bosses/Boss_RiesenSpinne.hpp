#ifndef _BOSS_RIESENSPINNE_HPP_
#define _BOSS_RIESENSPINNE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerRiesenSpinne : public GegnerClass {
  private:
    DirectGraphicsSprite Head;     // Graphics of the head
    DirectGraphicsSprite Legs[3];  // Graphics of the legs
    int ShotCount;
    int ShotMode;
    float LegsAnim[8];             // Animation phases of the 8 legs
    float HeadWinkel;              // Angle of head
    float HeadXOffset;             // X offset of the head
    float WalkDir;                 // Running direction
    float WalkCount;               // Counter for running
    float DamageWackel;            // Spider was injured
    float LastEnergy;
    float ShotDelay;
    float yBody;

  public:
    GegnerRiesenSpinne(int Wert1,
                       int Wert2,  // Constructor
                       bool Light);

    void StopCurrentAction();
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
    void DrawLeg(float x, float y, float winkel, int anim, int off, D3DCOLOR col);
    void RandomHandlung();
};

#endif
