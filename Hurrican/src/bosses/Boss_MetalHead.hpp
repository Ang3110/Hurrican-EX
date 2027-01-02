#ifndef _BOSS_METALHEAD_HPP_
#define _BOSS_METALHEAD_HPP_

#include "GegnerClass.hpp"
#include "MetalHeadJaw.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerMetalHead : public GegnerClass {
    static constexpr int MAXWIRBEL = 25;

    struct wirbel {
        float x, y;
        float w;
    };

  private:
    int ShotCount;
    MetalHeadJaw jaw;
    enum class Attack { Aimed, Spread, Bomb, Slam };
    Attack attack = Attack::Aimed;
    float KieferSpeed;
    float KieferPos;
    float TurbineOff;
    float Eye_Alpha;
    float Eye_Winkel;
    float SmokeCount;
    float ShotDelay;
    float GunWinkel;
    float NewX, NewY;
    void MoveToAttack(float x, float y, Attack next);

    wirbel Hals[MAXWIRBEL]{};
    void DrawNeck(int last);

    bool Moving;
    bool Turbine_dran;  // Whether the turbine is still attached

    DirectGraphicsSprite Kiefer;
    DirectGraphicsSprite Kiefer2;
    DirectGraphicsSprite Turbine;
    DirectGraphicsSprite Turbine2;
    DirectGraphicsSprite HalsGfx;
    DirectGraphicsSprite Flare;

    void DoMove();
    void WinkelToPlayer();

  public:
    GegnerMetalHead(int Wert1,
                    int Wert2,  // Constructor
                    bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
