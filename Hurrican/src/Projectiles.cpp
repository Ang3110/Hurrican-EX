// File : Projectiles.cpp

// --------------------------------------------------------------------------------------
//
// Projectiles (Gunshots) for Hurrican
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------


#include "Projectiles.hpp"
#include "Console.hpp"
#include "DX8Sound.hpp"
#include "Gameplay.hpp"
#include "Gegner_Helper.hpp"
#include "Globals.hpp"
#include "Logdatei.hpp"
#include "Partikelsystem.hpp"
#include "Player.hpp"
#include "Tileengine.hpp"
#include "Timer.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

// DKS - This was unnecessarily high. Changed to the correct figure:
//constexpr int MAX_SHOTGFX = 300;  // Maximum number of different graphics
constexpr int MAX_SHOTGFX = 264;  // Maximum number of different graphics

// --------------------------------------------------------------------------------------
// Variables
// --------------------------------------------------------------------------------------

DirectGraphicsSprite ProjectileGrafix[MAX_SHOTGFX];  // Graphics of Shots
RECT_struct ShotRect[MAX_SHOTGFX];                          // Rectangles for Level Collision
uint32_t bo, bu, bl, br;                             // Block values around the current projectile

float WinkelUebergabe;  // Extra "Parameter" for PushProjectile

namespace {
constexpr float beamWarmup = 45.0f;

// Widen left-firing attacks without shifting the muzzle. The renderer uses
// the current pane, while hit testing uses the locked arena in world space.
int LeftExtension(float origin, float viewLeft) {
    return std::max(0, static_cast<int>(std::ceil(origin - viewLeft)));
}
}

// --------------------------------------------------------------------------------------
// Projectile class functions
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

// DKS - Moved constructor assignments to CreateShot(), since there's no need to have
//      a constructor when CreateShot was always called immediately after allocating a shot.
//      Constructor is now empty inline in header. The original constructor was performing
//      redundant or unnecessary assignments.
//      Note that PushBlitzBeam() is an an exception and has been modified to account
//      for this change.
#if 0
ProjectileClass::ProjectileClass()
{
    xPos	= 0.0f;
    yPos	= 0.0f;
    xSpeed	= 0.0f;
    ySpeed	= 0.0f;
    xAcc	= 0.0f;
    yAcc	= 0.0f;
    Counter = 0.0f;
    Winkel  = -10000.0f;					// is used by the fewest shots
}
#endif  // 0

// --------------------------------------------------------------------------------------
// Create projectile of type "Art"
// --------------------------------------------------------------------------------------

void ProjectileClass::CreateShot(float x, float y, int Art, PlayerClass *pTemp) {
    xPos = x;
    yPos = y;
    xPosOld = x;
    yPosOld = y;
    ShotArt = Art;
    AnimPhase = 0;
    AnimCount = 0.0f;
    AnimEnde = 0;  // Standardly starting from a non-animated projectile
    AnimSpeed = 0.0f;
    BounceWalls = false;
    CheckBlock = true;
    HasGlow = false;
    ExplodeOnImpact = true;
    OwnDraw = false;

    // DKS - Moved the class's constructor assignments here, since there's no need to
    //      have a constructor when CreateShot() is always called immediately after
    //      allocating a new shot. PushBlitzBeam() is an exception and has been
    //      modified accordingly.
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    Counter = 0.0f;
    Winkel = -10000.0f;  // is used by the fewest shots

    // Angles between 0 and 360
    clampAngle(WinkelUebergabe);

    pParent = pTemp;

    switch (Art) {
        case DIAMONDSHOT:  // Diamond flying on the Punisher
        {
            auto punisher = std::find_if(Gegner.enemies.begin(), Gegner.enemies.end(),
                         [](const auto& pEnemy) { return pEnemy->GegnerArt == PUNISHER; });

            if (punisher == Gegner.enemies.end())
                return;

            GegnerClass *pAim = punisher->get();

            // DKS - Converted to float:

            float absx = pAim->xPos + 85 - xPos;  // Horizontal displacement
            float absy = pAim->yPos + 40 - yPos;  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 85;                                     // Use four times the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = absy;
            // DKS - off-by-one error:
            // AnimEnde = 9;
            AnimEnde = 8;
            AnimSpeed = 0.75f;

            Damage = 1000;
            DamagePlayer = false;
        } break;

        case SKELETOR_SHOT:  // Projectile from the Skeletor
        {
            Damage = 4;
            DamagePlayer = true;
            Winkel = WinkelUebergabe;

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 100);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 100);
            xSpeed = cos_deg(w) * 100.0f;
            ySpeed = sin_deg(w) * 100.0f;

        } break;

        case SPREADSHOT:  // Player's SpreadShot Straight Ahead
        {
            Damage = 6 - (static_cast<int>(pParent->CurrentWeaponLevel[pParent->SelectedWeapon] * 0.75f));
            DamagePlayer = false;
            Winkel = WinkelUebergabe;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 50);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 50);
            xSpeed = cos_deg(w) * 50.0f;
            ySpeed = sin_deg(w) * 50.0f;

            if (w == -90)
                xSpeed = 0.0f;

        } break;

        case SPREADSHOT2:  // Player's SpreadShot Straight Ahead
        {
            xPos -= 2.0f;
            yPos -= 2.0f;
            Damage = 6;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 50);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 50);
            xSpeed = cos_deg(w) * 50.0f;
            ySpeed = sin_deg(w) * 50.0f;

            if (w == -90)
                xSpeed = 0.0f;

        } break;

        case SPREADSHOTBIG:  // Player's SpreadShot Straight Ahead
        {
            Damage = 12;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;
            HasGlow = true;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 50);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 50);
            xSpeed = cos_deg(w) * 50.0f;
            ySpeed = sin_deg(w) * 50.0f;

            if (w == -90)
                xSpeed = 0.0f;

        } break;

        case SPREADSHOTBIG2:  // Player's SpreadShot Straight Ahead
        {
            xPos -= 4;
            yPos -= 4;
            Damage = 16;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;
            HasGlow = true;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 50);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 50);
            xSpeed = cos_deg(w) * 50.0f;
            ySpeed = sin_deg(w) * 50.0f;

            if (w == -90)
                xSpeed = 0.0f;

        } break;

        case LASERSHOT:  // Laser of the player
        {
            Damage = 8;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;
            HasGlow = true;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 60);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 60);
            xSpeed = cos_deg(w) * 60.0f;
            ySpeed = sin_deg(w) * 60.0f;

            if (w == -90)
                xSpeed = 0.0f;

            ExplodeOnImpact = false;
        } break;

        case LASERSHOT2:  // Laser of the player
        {
            Damage = 10;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;
            HasGlow = true;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 60);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 60);
            xSpeed = cos_deg(w) * 60.0f;
            ySpeed = sin_deg(w) * 60.0f;

            if (w == -90)
                xSpeed = 0.0f;

            // DKS - off-by-one error:
            // AnimEnde = 10;
            AnimEnde = 9;
            AnimSpeed = 0.25f;

            ExplodeOnImpact = false;
        } break;

        case LASERSHOTBIG:  // Giant laser of the player
        {
            Damage = 12;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;
            HasGlow = true;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 60);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 60);
            xSpeed = cos_deg(w) * 60.0f;
            ySpeed = sin_deg(w) * 60.0f;

            if (w == -90)
                xSpeed = 0.0f;

            ExplodeOnImpact = false;
        } break;

        case LASERSHOTBIG2:  // Giant laser of the player
        {
            Damage = 16;
            DamagePlayer = false;
            Winkel = WinkelUebergabe;
            HasGlow = true;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 60);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 60);
            xSpeed = cos_deg(w) * 60.0f;
            ySpeed = sin_deg(w) * 60.0f;

            if (w == -90)
                xSpeed = 0.0f;

            // DKS - off-by-one error:
            // AnimEnde = 10;
            AnimEnde = 9;
            AnimSpeed = 0.25f;

            ExplodeOnImpact = false;
        } break;

        case BOUNCESHOT1:  // BounceShot in large (divides into 2 medium shots)
        {
            Winkel = WinkelUebergabe;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 65);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 65);
            xSpeed = cos_deg(w) * 65.0f;
            ySpeed = sin_deg(w) * 65.0f;

            if (w == -90)
                xSpeed = 0.01f;

            DamagePlayer = false;
            Damage = 8;

            if (pParent->CurrentWeaponLevel[2] == 2)
                BounceWalls = true;

            OwnDraw = true;
        } break;

        case BOUNCESHOT2:  // BounceShot Mittel
        {
            Winkel = WinkelUebergabe;

            // depending on the weapon level often jump off
            Damage = pParent->CurrentWeaponLevel[pParent->SelectedWeapon] * 2 - 3;

            if (Damage > 8)
                Damage = 8;

            if (pParent != nullptr) {
                if (pParent->Blickrichtung == DirectionEnum::LINKS)
                    Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);
            }

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 65);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 65);
            xSpeed = cos_deg(w) * 65.0f;
            ySpeed = sin_deg(w) * 65.0f;

            if (w == -90)
                xSpeed = 0.01f;

            DamagePlayer = false;

            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] < 5)
                BounceWalls = true;
        } break;

        case BOUNCESHOT3:  // BounceShot Klein
        {
            Winkel = WinkelUebergabe;

            if (pParent != nullptr && pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 65);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 65);
            xSpeed = cos_deg(w) * 65.0f;
            ySpeed = sin_deg(w) * 65.0f;

            if (w == -90)
                xSpeed = 0.01f;

            DamagePlayer = false;

            // depending on the weapon level often jump off
            Damage = pParent->CurrentWeaponLevel[pParent->SelectedWeapon] - 3;

            if (Damage > 6)
                Damage = 6;

            BounceWalls = true;
        } break;

        case BOUNCESHOTBIG1:  // Riesen BounceShot in Gross
        {
            Winkel = WinkelUebergabe;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 65);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 65);
            xSpeed = cos_deg(w) * 65.0f;
            ySpeed = sin_deg(w) * 65.0f;

            if (w == -90)
                xSpeed = 0.01f;

            DamagePlayer = false;
            Damage = 20;

            if (pParent->CurrentWeaponLevel[2] == 2)
                BounceWalls = true;
        } break;

        case BOUNCESHOTBIG2:  // Giant BounceShot Means
        {
            Winkel = WinkelUebergabe;

            if (pParent != nullptr && pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 65);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 65);
            xSpeed = cos_deg(w) * 65.0f;
            ySpeed = sin_deg(w) * 65.0f;

            if (w == -90)
                xSpeed = 0.01f;

            DamagePlayer = false;
            Damage = 14;

            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] < 5)
                BounceWalls = true;
        } break;

        case BOUNCESHOTBIG3:  // Giant BounceShot
        {
            Winkel = WinkelUebergabe;

            if (pParent != nullptr && pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 65);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 65);
            xSpeed = cos_deg(w) * 65.0f;
            ySpeed = sin_deg(w) * 65.0f;

            if (w == -90)
                xSpeed = 0.01f;

            DamagePlayer = false;
            Damage = 12;
            BounceWalls = true;
        } break;

        case WALKER_LASER:  // Laser of the Walker
        {
            xSpeed = -30.0f;
            ySpeed = 0.0f;
            Damage = 2;
            DamagePlayer = true;
            HasGlow = true;
            ExplodeOnImpact = false;
        } break;

        case WALKER_LASER2:  // Laser of the Walker
        {
            xSpeed = 30.0f;
            ySpeed = 0.0f;
            Damage = 2;
            DamagePlayer = true;
            HasGlow = true;
            ExplodeOnImpact = false;
            ShotArt = WALKER_LASER;
        } break;

        case SPIDER_LASER:  // Spider laser
        {
            xSpeed = -60.0f;
            ySpeed = 0.0f;
            Damage = 10;
            DamagePlayer = true;
            ShotArt = WALKER_LASER;
        } break;

        case CANONBALL:  // The tower ball on the left
        {
            xSpeed = -30.0f;
            ySpeed = 0.0f;
            Damage = 8;
            DamagePlayer = true;
        } break;

        case CANONBALL2:  // The tower ball on the right
        {
            ShotArt = CANONBALL;
            xSpeed = 30.0f;
            ySpeed = 0.0f;
            Damage = 8;
            DamagePlayer = true;
        } break;

        case BOMBE:  // Players bomb
        {
            // DKS - off-by-one error:
            // AnimEnde	 = 16;
            AnimEnde = 15;
            AnimSpeed = 0.5f;
            Damage = 30;
            DamagePlayer = false;
        } break;

        case BOMBEBIG:  // large player bomb
        {
            // DKS - off-by-one error:
            // AnimEnde	 = 16;
            AnimEnde = 15;
            AnimSpeed = 0.5f;
            Damage = 90;
            DamagePlayer = false;
        } break;

        case SUCHSCHUSS:  // Ball of the ceiling tower shooting directly at the player
        {
            PlayerClass *pAim;

            if (pParent == nullptr)
                pAim = ChooseAim();
            else
                pAim = pParent;

            // DKS - Converted to float:

            float absx = pAim->xpos + 35 - xPos;  // Horizontal displacement
            float absy = pAim->ypos + 40 - yPos;  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 20;                                     // Use four times the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = absy;

            Damage = 8;
            DamagePlayer = true;
        } break;

        case STRAIGHTSCHUSS:  // Projectile directly up (spitter and rail enemy)
        {
            ySpeed = -20.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case STRAIGHTSCHUSS2:  // Projectile directly down (rail enemy)
        {
            ySpeed = 20.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SPITTERBOMBESHOTLO: {
            ySpeed = -8.0f;
            xSpeed = -20.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SPITTERBOMBESHOTLM: {
            xSpeed = -25.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SPITTERBOMBESHOTLU: {
            ySpeed = 8.0f;
            xSpeed = -20.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SPITTERBOMBESHOTRO: {
            ySpeed = -8.0f;
            xSpeed = 20.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SPITTERBOMBESHOTRM: {
            xSpeed = 25.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SPITTERBOMBESHOTRU: {
            ySpeed = 8.0f;
            xSpeed = 20.0f;
            Damage = 8;
            DamagePlayer = true;
            ShotArt = SUCHSCHUSS;
        } break;

        case SHIELDSPAWNER:  // Protection shield emitter
        {
            Damage = 10;
            DamagePlayer = false;
            ySpeed = 0.0f;
            xSpeed = 1.0f;
            // DKS - off-by-one error:
            // AnimEnde = 10;
            AnimEnde = 9;
            AnimSpeed = 1.0f;
            ExplodeOnImpact = false;
        } break;

        case SHIELDSPAWNER2:  // Protection shield emitter
        {
            Damage = 10;
            DamagePlayer = false;
            ySpeed = static_cast<float>(M_PI);
            xSpeed = 1.0f;
            ShotArt = SHIELDSPAWNER;
            // DKS - off-by-one error:
            // AnimEnde = 10;
            AnimEnde = 9;
            AnimSpeed = 1.0f;
            ExplodeOnImpact = false;
        } break;

        case SUCHSCHUSS2:  // Blue projectile of the giant wasps, right on the player
        {
            PlayerClass *pAim = ChooseAim();

            // DKS - Converted to float:

            float absx = pAim->xpos + 35 - xPos - 20;  // Horizontal displacement
            float absy = pAim->ypos + 40 - yPos - 20;  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 20;                                     // Setting the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = absy;

            Damage = 12;
            DamagePlayer = true;

            AnimEnde = 3;
            AnimSpeed = 0.5f;
            HasGlow = true;
        } break;

        case TURRIEXTRAWURST: {
            Counter = WinkelUebergabe;

            ySpeed = -16.0f;
            yAcc = 1.0f;

            Damage = 50;
            DamagePlayer = true;

            AnimEnde = 24;
            AnimSpeed = 0.5f;
        } break;

        case GOLEMSCHUSS:  // Golem search shot
        {
            Winkel = WinkelUebergabe;

            xSpeed = -WinkelUebergabe;
            ySpeed = -40;
            yAcc = 10.0f;
            Counter = -ySpeed;

            if (static_cast<int>(xSpeed) % 2 == 0) {
                ySpeed *= -1.0f;
                yAcc *= -1.0f;
            }

            Damage = 50;
            DamagePlayer = true;

            AnimEnde = 24;
            AnimSpeed = 0.5f;
        } break;

        case SPIDERSLOW:  // Slow spider shot
        {
            PlayerClass *pAim = ChooseAim();

            // DKS - Converted to float:

            float absx = pAim->xpos + 35 - xPos - 20;  // Horizontal displacement
            float absy = pAim->ypos + 40 - yPos - 20;  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 20;                               // Setting the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = absy;

            Damage = 30;
            DamagePlayer = true;

            AnimEnde = 24;
            AnimSpeed = 0.5f;
        } break;

        case SPIDERLASER:  // Feter spider lasers
        {
            CheckBlock = false;
            Damage = 10;
            DamagePlayer = true;

            AnimCount = 0.0f;
            AnimSpeed = 0.0f;
            AnimPhase = 1;
            ExplodeOnImpact = false;
            OwnDraw = true;

            ShotRect[SPIDERLASER].left = 0;
            ShotRect[SPIDERLASER].right = 0;
            ShotRect[SPIDERLASER].top = 0;
            ShotRect[SPIDERLASER].bottom = 0;
        } break;

        case SPIDERSHOT:  // Projectile of the spider
        {
            Winkel = WinkelUebergabe;

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = -float (sin (w * PI / 180.0f) * 50);
            // ySpeed	  = float (cos (w * PI / 180.0f) * 50);
            xSpeed = -sin_deg(w) * 50.0f;
            ySpeed = cos_deg(w) * 50.0f;

            Damage = 10;
            DamagePlayer = true;
            ExplodeOnImpact = false;
        } break;

        case SPIDERSHOTLANGSAM:  // Projectile of the spider
        {
            Winkel = WinkelUebergabe;

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = -float (sin (w * PI / 180.0f) * 25);
            // ySpeed	  = float (cos (w * PI / 180.0f) * 25);
            xSpeed = -sin_deg(w) * 25.0f;
            ySpeed = cos_deg(w) * 25.0f;

            Damage = 10;
            DamagePlayer = true;

            ShotArt = SPIDERSHOT;
        } break;

        case SPIDERSHOT2:  // Projectile of the spider
        {
            xSpeed = -20.0f;
            ySpeed = -static_cast<float>(GetRandom(12) + 5);
            yAcc = static_cast<float>(GetRandom(10) + 5) / 5.0f;

            if (GetRandom(2) == 0) {
                ySpeed *= -1.0f;
                yAcc *= -1.0f;
            }

            Damage = 10;
            DamagePlayer = true;
            BounceWalls = true;
            AnimCount = 1.0f;
        } break;

        case SPIDERSHOT3:  // Projectile of the spider
        {
            ySpeed = -40.0f;
            Damage = 10;
            DamagePlayer = true;
            AnimCount = 1.0f;
            ShotArt = SPIDERSHOT2;
        } break;

        case PHARAOLASER:  // Laser of the pharaoh's head shooting directly at the player
        {
            // Launch and steer toward the same player in co-op.
            if (!pParent || pParent->Handlung == PlayerActionEnum::TOT)
                pParent = ChooseAim();
            const float dx = pParent->xpos + 35.0f - (xPos + 24.0f);
            const float dy = pParent->ypos + 40.0f - (yPos + 24.0f);
            const float distance = std::sqrt(dx * dx + dy * dy);
            xSpeed = distance > 0.0f ? 40.0f * dx / distance : 40.0f;
            ySpeed = distance > 0.0f ? 40.0f * dy / distance : 0.0f;

            Damage = 40;
            DamagePlayer = true;

            AnimEnde = 3;
            AnimSpeed = 0.5f;
        } break;

        // DKS - NOTE: this projectile was never actually used in the game (commented out in Partikelsystem.cpp)
        case FLAMEWALL:  // Rising wall of fire created from the spider grenade
        {
            xSpeed = 40.0f;
            ySpeed = -20.0f;
            yAcc = 2.0f;

            Damage = 40;
            DamagePlayer = true;

            AnimEnde = 6;
            AnimSpeed = 1.0f;

            SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);
            CheckBlock = false;
            ExplodeOnImpact = false;
        } break;

        case POWERLINE:  // Powerline left
        {
            xSpeed = -80.0f;
            ySpeed = 0.0f;
            Damage = 20;
            DamagePlayer = false;
            HasGlow = true;
            ExplodeOnImpact = false;
        } break;

        case POWERLINE2:  // Powerline on the right
        {
            ShotArt = POWERLINE;
            xSpeed = 80.0f;
            ySpeed = 0.0f;
            AnimPhase = 1;
            Damage = 12;
            DamagePlayer = false;
            HasGlow = true;
            ExplodeOnImpact = false;
        } break;

        case FLAMME:  // Sliver flame from the barrel
        {
            ShotArt = FLAMME;
            xSpeed = static_cast<float>(GetRandom(120) - 60) / 3.0f;
            ySpeed = -static_cast<float>(GetRandom(60) + 30) / 2.0f;
            yAcc = 4.0f;
            Damage = 50;
            AnimEnde = 7;
            AnimSpeed = static_cast<float>(GetRandom(20) + 20) / 100.0f;
            DamagePlayer = false;
        } break;

        case FEUERFALLE_LAVAMANN:  // Flame of the Lavaman
        {
            AnimEnde = 29;
            AnimPhase = 6 + GetRandom(3);
            AnimSpeed = (GetRandom(3) + 10) / 20.0f;
            Damage = 1;
            ySpeed = 1.0f;
            DamagePlayer = true;
            xSpeed = static_cast<float>(GetRandom(20) - 10) / 8.0f;
            CheckBlock = false;
            ExplodeOnImpact = false;
            OwnDraw = true;

        } break;

        case FEUERFALLE:  // Flame of the wall flamethrower at the top
        {
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 20.0f;
            Damage = 1;
            DamagePlayer = true;
            ySpeed = -20.0f;
            xSpeed = static_cast<float>(GetRandom(20) - 10) / 8.0f;
            yPos -= 40;
            xPos += 5;
            ExplodeOnImpact = false;
            Winkel = static_cast<float>(GetRandom(360));
            OwnDraw = true;

        } break;

        case FIREBALL:  // Mini dragon fireball
        {
            Damage = 15;
            DamagePlayer = true;
            AnimCount = 0.1f;

            Winkel = WinkelUebergabe;
            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 50);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 50);
            xSpeed = cos_deg(w) * 50.0f;
            ySpeed = sin_deg(w) * 50.0f;
        } break;

        case FIREBALL_BIG:  // Mini dragon fireball
        {
            AnimCount = 0.1f;
            Damage = 30;
            DamagePlayer = true;

            Winkel = WinkelUebergabe;
            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 50);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 50);
            xSpeed = cos_deg(w) * 50.0f;
            ySpeed = sin_deg(w) * 50.0f;
        } break;

        case FIREBALL_BOMB:  // Metal head fire bomb
        {
            Damage = 30;
            DamagePlayer = true;

            float absx = pParent->xpos + 35 - (xPos + 50);
            float absy = pParent->ypos + 40 - (yPos + 180);

            xSpeed = absx / 10.0f;
            Damage = 10;
            ySpeed = absy / 10.0f;
            yAcc = 3.0f;

            Winkel = static_cast<float>(GetRandom(360));
        } break;

        case ROTZSHOT:  // Shuss of the germinated pot
        {
            Damage = 12;
            DamagePlayer = true;

            Winkel = WinkelUebergabe;
            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 40);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 30);
            xSpeed = cos_deg(w) * 40.0f;
            ySpeed = sin_deg(w) * 30.0f;

            yAcc = 5.0f;
            AnimEnde = 24;
            AnimSpeed = 0.2f;

            Counter = 0.2f;
        } break;

        case GOLEMSAEULE:  // Flame column of the golem
        {
            Damage = 1;
            DamagePlayer = true;
            xSpeed = -static_cast<float>(GetRandom(10) + 5);
            CheckBlock = false;
            AnimCount = 0.0f;

        } break;

        case FEUERFALLE2:  // Flame of the wall flamethrower on the right
        {
            ShotArt = FEUERFALLE;
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 20.0f;
            Damage = 1;
            DamagePlayer = true;
            ySpeed = (static_cast<float>(GetRandom(20) - 10) / 8.0f) - 1.0f;
            xSpeed = 25.0f;
            yPos -= 7 + (static_cast<float>(GetRandom(20)) / 10.0f);
            xPos += 33;
            ExplodeOnImpact = false;
            Winkel = static_cast<float>(GetRandom(360));
            OwnDraw = true;

        } break;

        case FEUERFALLE3:  // Flame of the wall flamethrower below
        {
            ShotArt = FEUERFALLE;
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 20.0f;
            Damage = 1;
            DamagePlayer = true;
            ySpeed = 20.0f;
            xSpeed = static_cast<float>(GetRandom(20) - 10) / 8.0f;
            yPos += 30;
            ExplodeOnImpact = false;
            Winkel = static_cast<float>(GetRandom(360));
            OwnDraw = true;

        } break;

        case FEUERFALLE4:  // Flame of the wall flamethrower on the left
        {
            ShotArt = FEUERFALLE;
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 20.0f;
            Damage = 1;
            DamagePlayer = true;
            ySpeed = (static_cast<float>(GetRandom(20) - 10) / 8.0f) - 1.0f;
            xSpeed = -25.0f;
            yPos -= 15 + (static_cast<float>(GetRandom(20)) / 10.0f);
            xPos -= 28;
            ExplodeOnImpact = false;
            Winkel = static_cast<float>(GetRandom(360));
            OwnDraw = true;

        } break;

        case SPIDERFIRE:  // Flame of the Fire Spider (like search shot)
        {
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 30.0f;
            Damage = 1;
            DamagePlayer = true;

            // DKS - Converted to float:

            float absx = pParent->xpos + 35 - xPos;  // Horizontal displacement
            float absy = pParent->ypos + 40 - yPos;  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 20;                                    // Speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;
            xSpeed = absx;
            ySpeed = absy;

            Damage = 4;
            CheckBlock = false;
            ExplodeOnImpact = false;
            Winkel = static_cast<float>(GetRandom(360));
            OwnDraw = true;
        } break;

        case WALKERFIRE:  // Flame of the Fire Walker
        {
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 30.0f;
            Damage = 1;
            DamagePlayer = true;

            // DKS - Converted to float:

            float absx = pParent->xpos + 35 - xPos;  // Horizontal displacement
            float absy = pParent->ypos + 5 - yPos;   // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 22;                                     // Use four times the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = std::clamp(absy, -5.0f, 5.0f);

            if (xSpeed > 0.0f)
                if (xSpeed < 5.0f)
                    xSpeed = 5.0f;

            if (xSpeed < 0.0f)
                if (xSpeed > -5.0f)
                    xSpeed = -5.0f;

            Damage = 4;
            CheckBlock = false;

            Winkel = static_cast<float>(GetRandom(360));
            OwnDraw = true;
            ExplodeOnImpact = false;

            ShotArt = SPIDERFIRE;
        } break;

        case ELEKTROSCHUSS: {
            Counter = 1000;
            DamagePlayer = true;
            Damage = 1000;
            ExplodeOnImpact = false;
            ySpeed = 25.0f;
            xSpeed = -3.0f;
            HasGlow = true;
        } break;

        case ELEKTROPAMPE: {
            CheckBlock = false;
            Counter = 1500;
            AnimEnde = 4;
            AnimSpeed = 0.5f;
            DamagePlayer = true;

            Damage = 20;
            ExplodeOnImpact = false;
        } break;

        case PLAYERFIRE:  // Flame of the player
        {
            Counter = 255;
            AnimEnde = 29;
            AnimSpeed = (GetRandom(3) + 10) / 40.0f;
            DamagePlayer = false;

            Damage = 20;
            CheckBlock = true;

            Winkel = WinkelUebergabe - 5 + GetRandom(10);
            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 35);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 35);
            xSpeed = cos_deg(w) * 35.0f;
            ySpeed = sin_deg(w) * 35.0f;

            Winkel = static_cast<float>(GetRandom(360));

            if (w == -90)
                xSpeed = 0.0f;

            ExplodeOnImpact = false;
            OwnDraw = true;
        } break;

        case KRABBLERLASER1:  // Ceiling crawler laser
        {
            Damage = 8;
            DamagePlayer = true;
            ySpeed = 30.0f;
            ExplodeOnImpact = false;
        } break;

        case KRABBLERLASER2:  // Laser of the left wallKrabbler
        {
            Damage = 8;
            DamagePlayer = true;
            xSpeed = 30.0f;
            ExplodeOnImpact = false;
        } break;

        case KRABBLERLASER3:  // Laser of the right wallKrabbler
        {
            Damage = 8;
            DamagePlayer = true;
            xSpeed = -30.0f;
            ExplodeOnImpact = false;
        } break;

        case GRENADE:  // Grenades
        {
            Winkel = WinkelUebergabe;

            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                Winkel = static_cast<float>((static_cast<int>(Winkel) + 180) % 360);

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 60);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 60) - 6.0f;
            xSpeed = cos_deg(w) * 60.0f;
            ySpeed = sin_deg(w) * 60.0f - 6.0f;

            yPos -= 2;
            yAcc = 5.0f;
            BounceWalls = false;
            Damage = 300;
            DamagePlayer = false;
        } break;

        case ROCKET:  // Ordinary missile
        {
            xSpeed = -50.0f;
            Damage = 100;
            DamagePlayer = true;
        } break;

        case ROCKETSPIDER:  // Rocket of the giant spider
        {
            AnimPhase = 0;
            AnimCount = 5.0f;
            ySpeed = -60.0f;
            Damage = 40;
            DamagePlayer = true;
        } break;

        case ROCKETWERFER:  // Rocket launcher rocket
        {
            AnimPhase = 0;

            if (pParent->xpos > x)
                AnimPhase = 1;

            if (pParent->ypos + 60 < y)
                ySpeed = -20.0f;
            else
                ySpeed = 20.0f;

            xSpeed = 0.0f;
            Damage = 40;
            DamagePlayer = true;

        } break;

        case ROBOROCKET:  // Rocket of the RoboMans
        {
            AnimPhase = 0;
            xSpeed = -30.0f;

            if (pParent->xpos > x) {
                AnimPhase = 1;
                xSpeed = 30.0f;
            }

            Damage = 40;
            DamagePlayer = true;

            ShotArt = ROCKETWERFER;

        } break;

        case ARCSHOT:  // Projectile flying in the bow
        {
            ySpeed = -30.0f;
            yAcc = 4.0f;
            Damage = 10;
            DamagePlayer = true;
        } break;

        case EVILROUND1:  // Evil Hurrican's radial attack
        {
            xSpeed = -50.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND2:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = -45.0f;
            ySpeed = -8.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND3:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = -40.0f;
            ySpeed = -16.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND4:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = -30.0f;
            ySpeed = -24.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND5:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = -20.0f;
            ySpeed = -32.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND6:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = -10.0f;
            ySpeed = -40.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND7:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = 10.0f;
            ySpeed = -40.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND8:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = 20.0f;
            ySpeed = -32.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUND9:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = 30.0f;
            ySpeed = -24.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUNDA:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = 40.0f;
            ySpeed = -16.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUNDB:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = 45.0f;
            yAcc = 8.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILROUNDC:  // Evil Hurrican's radial attack
        {
            ShotArt = EVILROUND1;
            xSpeed = 50.0f;
            yAcc = 5.0f;
            Damage = 20;
            DamagePlayer = true;
        } break;

        case SNOWBOMB:  // Snow Bomb
        {
            xSpeed = -8.0f;
            ySpeed = 26.0f;
            Damage = 40;
            DamagePlayer = true;
            AnimEnde = 19;
            AnimSpeed = 0.7f;
        } break;

        case FETTESPINNESHOT:  // Projectile of the large spider right
        {
            xSpeed = 30.0f;
            Damage = 20;
            DamagePlayer = true;
            AnimEnde = 3;
            AnimSpeed = 0.5f;
            HasGlow = true;
        } break;

        case FETTESPINNESHOT2:  // Projectile of the large spider left
        {
            xSpeed = -30.0f;
            Damage = 20;
            DamagePlayer = true;
            AnimEnde = 3;
            AnimSpeed = 0.5f;
            HasGlow = true;
        } break;

        case EIERBOMBE:  // Eggboms that the eggman lays and that rolls towards the Hurrican
        {
            if (pParent->xpos + 40 < xPos + 20)
                xSpeed = -18.0f;
            else
                xSpeed = 18.0f;

            Damage = 40;
            DamagePlayer = true;
            AnimSpeed = 0.5f;

            // Running left or right.
            if (xSpeed < 0.0f) {
                AnimPhase = 18;
                AnimEnde = 19;
            } else {
                AnimPhase = 0;
                AnimEnde = 19;
            }

        } break;

        case SNOWBOMBSMALL:  // Snow Bomb
        {
            xSpeed = (GetRandom(80) - 40) / 5.0f;
            ySpeed = -(GetRandom(40) + 80) / 5.0f;
            yAcc = 5.0f;
            Damage = 15;
            DamagePlayer = true;
            AnimEnde = 19;
            AnimSpeed = 0.7f;
        } break;

        case TORPEDO:  // Torpedo projectile
        {
            if (pParent->xpos > x) {
                AnimPhase = 1;
                xSpeed = 20.0f;
            } else {
                AnimPhase = 0;
                xSpeed = -20.0f;
            }

            AnimCount = 2.0f;

            Damage = 20;
            DamagePlayer = true;
        } break;

        case EVILSHOT:  // Projectile of Evil Hurrican on the right
        {
            xSpeed = 65.0f;
            Damage = 10;
            DamagePlayer = true;
        } break;

        case EVILSHOT2:  // Projectile of Evil Hurrican left
        {
            xSpeed = -65.0f;
            Damage = 10;
            DamagePlayer = true;
        } break;

        case EVILBLITZ:  // Lightning of the Evil Hurris High
        {
            AnimEnde = 1;
            AnimSpeed = 0.7f;
            Damage = 50;
            ySpeed = -20.0f;
            yAcc = -1.0f;
            DamagePlayer = true;
            ExplodeOnImpact = false;
        } break;

        case EVILBLITZ2:  // Lightning Down of Evil Hurris
        {
            Damage = 100;
            AnimSpeed = 0.5f;
            AnimEnde = 1;
            ySpeed = 30;
            DamagePlayer = true;
            ExplodeOnImpact = false;
        } break;

        case UFOLASER:  // Laser of the UFO
        {
            HasGlow = true;
            AnimEnde = 9;
            AnimSpeed = 0.25f;
            Damage = 20;
            ySpeed = 20.0f;
            yAcc = 10.0f;
            DamagePlayer = true;
            ExplodeOnImpact = false;
        } break;

        case STELZLASER:  // Laser of the stilt walker on the left
        {
            AnimPhase = 1;
            xSpeed = -30.0f;
            Damage = 8;
            ySpeed = 15.0f + g_Fahrstuhl_Speed;
            DamagePlayer = true;
            ExplodeOnImpact = false;
        } break;

        case STELZLASER2:  // Laser of the stilt walker on the right
        {
            ShotArt = STELZLASER;

            AnimPhase = 0;
            xSpeed = 30.0f;
            Damage = 8;
            ySpeed = 15.0f + g_Fahrstuhl_Speed;
            DamagePlayer = true;
        } break;

        case PFLANZESHOT:  // Projectile of the plant
        {
            float absx = pParent->xpos + 35 - (xPos + 20);
            float absy = pParent->ypos + 40 - (yPos + 20) - 160;

            xSpeed = absx / 10.0f;
            Damage = 10;
            ySpeed = absy / 10.0f;
            yAcc = 3.25f;
            DamagePlayer = true;
            AnimEnde = 3;
            AnimSpeed = 0.25f;
            HasGlow = true;
        } break;

        case BRATKLOPSSHOT:  // Search shot of the Bratklops
        {
            // DKS - Converted to float:

            float absx = pParent->xpos + 35 - (xPos + 30);  // Horizontal displacement
            float absy = pParent->ypos + 40 - (yPos + 30);  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 20;                                     // Use four times the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = absy;

            Damage = 40;
            DamagePlayer = true;
            OwnDraw = true;
        } break;

        case DRONEBULLET:  // Projectile of the drone
        {
            xSpeed = 40.0f;
            ySpeed = 9.0f;
            Damage = 6;
            DamagePlayer = true;
            AnimEnde = 3;
            AnimSpeed = 0.2f;
        } break;

        case DRONEBULLET2:  // Projectile of the drone
        {
            xSpeed = -40.0f;
            ySpeed = 9.0f;
            Damage = 6;
            DamagePlayer = true;
            AnimEnde = 3;
            AnimSpeed = 0.2f;
            ShotArt = DRONEBULLET;
        } break;

        case SCHLEIMSHOT:  // Projectile of the drone
        {
            // DKS - Converted to float:

            float absx = pParent->xpos + 35 - xPos;  // Horizontal displacement
            float absy = pParent->ypos + 40 - yPos;  // Vertical displacement

            // DKS - Converted to float:
            float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
            speed = speed * 20;                                     // Use four times the speed

            absx = speed * absx;  // Set both velocity components
            absy = speed * absy;  // (xSpeed*ySpeed is 4)

            xSpeed = absx;
            ySpeed = absy;

            Damage = 8;
            DamagePlayer = true;
        } break;

        case LAFASSSHOT:  // The falling barrel
        {
            xSpeed = WinkelUebergabe;
            ;
            ySpeed = 0.0f;
            yAcc = 5.0f;

            AnimEnde = 14;
            AnimSpeed = 1.0f;

            Damage = 8000;
            DamagePlayer = false;
        } break;

        case FLUGLASER:  // Laser of the flying gun
        {
            Damage = 15;
            DamagePlayer = true;
            Winkel = WinkelUebergabe;

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 40);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 40);
            xSpeed = cos_deg(w) * 40.0f;
            ySpeed = sin_deg(w) * 40.0f;
        } break;

        case EISZAPFENSHOT:  // Ice-tip projectile
        {
            Damage = 12;
            DamagePlayer = true;
            Winkel = WinkelUebergabe;

            int w = static_cast<int>(Winkel) - 90;
            w = w % 360;

            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
            // xSpeed	  = float (cos (w * PI / 180.0f) * 40);
            // ySpeed	  = float (sin (w * PI / 180.0f) * 40);
            xSpeed = cos_deg(w) * 40.0f;
            ySpeed = sin_deg(w) * 40.0f;
        } break;

        case ARCSHOTLEFT:  // Projectile flying on the left
        {
            ShotArt = ARCSHOT;
            ySpeed = -30.0f;
            xSpeed = -8.0f * WinkelUebergabe;
            yAcc = 4.0f;
            Damage = 10;
            DamagePlayer = true;
        } break;

        case ARCSHOTRIGHT:  // Projectile flying in the bow right
        {
            ShotArt = ARCSHOT;
            ySpeed = -30.0f;
            xSpeed = 8.0f * WinkelUebergabe;
            yAcc = 4.0f;
            Damage = 10;
            DamagePlayer = true;
        } break;

        case SMARTBOMB:  // Smartbomb
        {
            AnimCount = 32.0f;
            DamagePlayer = false;
            CheckBlock = false;
            ExplodeOnImpact = false;
            Damage = static_cast<int>(255.0f - AnimCount) * 2;
            OwnDraw = true;
        } break;

        case BLUEBOMB: {
            AnimSpeed = 0.5f;
            DamagePlayer = true;
            Damage = 20;
            AnimEnde = 19;
            ySpeed = 10.0f;
            yAcc = 10.0f;
        } break;

        case SKELETORGRANATE: {
            AnimEnde = 9;
            AnimSpeed = 0.5f;
            Damage = 40;
            Counter = 1.0f;
            DamagePlayer = false;

            if (WinkelUebergabe > 180.0f)
                WinkelUebergabe = -(360.0f - WinkelUebergabe);

            xSpeed = WinkelUebergabe * 1.8f;
            ySpeed = -18.0f;

            yAcc = 6.2f;
        } break;

        default:
            break;
    }
}

// --------------------------------------------------------------------------------------
// Test shots for collision with enemies or players
// --------------------------------------------------------------------------------------

void ProjectileClass::CheckCollision() {
    for (auto& pEnemy: Gegner.enemies)  // Not all through yet?
    {
        if (pEnemy->Active &&                                                // Is the enemy active at all?
            pEnemy->Destroyable &&                                           // and can be destroyed.
            pEnemy->Energy > 0.0f && ShotArt != BOMBE &&                     // And the projectile is not a bomb?
            !(pEnemy->GegnerArt == POWERBLOCK && ShotArt == SHIELDSPAWNER))  // and no powerblock + shield
        {
            // When BlitzBeam dynamically adjust the size of the rect
            if (ShotArt == BLITZBEAM) {
                // DKS - Fixed ending commas on next two lines, changed to semicolons. No idea why they were commas.
                ShotRect[BLITZBEAM].left = Damage / 4;
                ShotRect[BLITZBEAM].top = Damage / 4;
                ShotRect[BLITZBEAM].right = ShotRect[BLITZBEAM].left + (Damage / 2);
                ShotRect[BLITZBEAM].bottom = ShotRect[BLITZBEAM].top + (Damage / 2);
            }

            // Do the rectangles overlap?
            if (SpriteCollision(xPos, yPos, ShotRect[ShotArt], pEnemy->xPos, pEnemy->yPos,
                                GegnerRect[pEnemy->GegnerArt]) &&
                (!DamagePlayer || (ShotArt == FEUERFALLE && pEnemy->GegnerArt != LAVAMANN) ||
                 pEnemy->GegnerArt == SCHLEUSEH || pEnemy->GegnerArt == SCHLEUSEV)) {
                // Blinking if not yet blinking
                if (pEnemy->DamageTaken <= 0.0f)
                    pEnemy->RegisterHit(DamagePlayer ? nullptr : pParent);

                float BossZiehtWenigerAb = 1.0f;

                if ((ShotArt == GRENADE || ShotArt == POWERLINE || ShotArt == SMARTBOMB) &&
                    pEnemy->GegnerArt >= STAHLFAUST && pEnemy->GegnerArt < PARTIKELSPAWN)
                    BossZiehtWenigerAb = 0.7f;

                // In 2 player mode, the enemies are nastier
                if (NUMPLAYERS == 2)
                    BossZiehtWenigerAb *= 0.75f;

                // Projectile explodes upon impact?
                if (ExplodeOnImpact) {
                    // Then move on to Energy
                    pEnemy->Energy -= Damage * BossZiehtWenigerAb;

                    // Powerline? then eliminate everything with Energy < 40 :
                    if (ShotArt == POWERLINE && pEnemy->Energy < 40)
                        pEnemy->Energy = 0;

                    // DKS - Added function WaveIsPlaying() to SoundManagerClass:
                    if (!SoundManager.WaveIsPlaying(SOUND::HIT + pEnemy->HitSound))
                        SoundManager.PlayWave(50, 128, 21000 + SDL_rand(1000), SOUND::HIT + pEnemy->HitSound);

                    Damage = 0;     // and make them disappear
                    ExplodeShot();  // But it also explodes =
                } else {
                    // Was it a laser or a powerline or something like that?
                    pEnemy->Energy -= Timer.sync(BossZiehtWenigerAb * Damage);  // Then he flies.

                    // Hit-Sound
                    // DKS - Added function WaveIsPlaying() to SoundManagerClass:
                    if (!SoundManager.WaveIsPlaying(SOUND::HIT + pEnemy->HitSound))
                        SoundManager.PlayWave(50, 128, 21000, SOUND::HIT + pEnemy->HitSound);
                }  // Continue to move after energy

                if (pEnemy->GegnerArt == SCHNEEKOPPE) {
                    if (ShotArt != SMARTBOMB)
                        Damage = 0;

                    if (pEnemy->LastAction == -1 && (ShotArt == SMARTBOMB || fabs(xSpeed) >= fabs(ySpeed))) {
                        pEnemy->xSpeed *= -0.75f;
                        pEnemy->LastAction = 0;

                        if (ySpeed > 0.0f)
                            pEnemy->ySpeed += 8.0f;
                        if (ySpeed < 0.0f)
                            pEnemy->ySpeed -= 8.0f;
                    }
                }

                if (ShotArt != SMARTBOMB && (pEnemy->GegnerArt == SKULL || pEnemy->GegnerArt == PUNISHER)) {
                    float mul;

                    if (ShotArt != DIAMONDSHOT)
                        mul = 0.05f;
                    else
                        mul = 0.2f;

                    pEnemy->xSpeed += xSpeed * mul;
                    pEnemy->ySpeed += ySpeed * mul;

                    if (ShotArt != PLAYERFIRE) {
                        Damage = 0;
                        ExplodeShot();
                    }
                }

                // Change the pAim
                if (pEnemy->TimeToChange <= 0.0f) {
                    pEnemy->TimeToChange = 30.0f;

                    if (GetRandom(2) == 0 && pParent != nullptr)
                        pEnemy->pAim = pParent;
                }
            }
        }
    }
}

// --------------------------------------------------------------------------------------
// Projectile rendering
// --------------------------------------------------------------------------------------

void ProjectileClass::Render() {

    // Projectile rendering
    //
    if (Damage <= 0)
        return;

    if (ShotArt == GOLEMSCHUSS || ShotArt == TURRIEXTRAWURST) {
        Projectiles.QueueLight(Projectiles.LavaFlare, xPos - TileEngine.XOffset - 21.0f,
                               yPos - TileEngine.YOffset - 21.0f, 0xAA88FF00, 62);
    }

    // Only opaque bodies belong behind the scenery. Queue the actual
    // emissive sprite as well as its halo for this camera.
    auto &sprite = ProjectileGrafix[ShotArt];
    const float x = xPos - TileEngine.XOffset;
    const float y = yPos - TileEngine.YOffset;
    if (!OwnDraw && (ShotArt >= FLAMME || ShotArt == GOLEMSAEULE)) {
        const float angle = Winkel > -10000.0f ? Winkel : 0.0f;
        Projectiles.QueueLight(sprite, x - 0.5f, y - 0.5f, 0xFFFFFFFF, 0, AnimPhase, angle);
    } else if (!OwnDraw) {
        DirectGraphics.SetColorKeyMode();

        // DKS - There is no need to compute this, it's already in the sprite's itsPreCalcedRects array:
        // int xfs, yfs, xfc
        // xfs = ProjectileGrafix[ShotArt].itsXFrameSize;
        // yfs = ProjectileGrafix[ShotArt].itsYFrameSize;
        // xfc = ProjectileGrafix[ShotArt].itsXFrameCount;
        // RECT_struct Rect;
        //// Calculate the section
        // Rect.top	= (AnimPhase/xfc) * yfs;
        // Rect.left	= (AnimPhase%xfc) * xfs;
        // Rect.right  = Rect.left + xfs;
        // Rect.bottom = Rect.top  + yfs;

        RECT_struct &Rect = ProjectileGrafix[ShotArt].itsPreCalcedRects[AnimPhase];

        // Vertex coordinates
        float l = -TileEngine.XOffset + xPos - 0.5f;                                 // Left
        float r = -TileEngine.XOffset + xPos + (Rect.right - Rect.left - 1) + 0.5f;  // Right
        float o = -TileEngine.YOffset + yPos - 0.5f;                                 // Top
        float u = -TileEngine.YOffset + yPos + (Rect.bottom - Rect.top - 1) + 0.5f;  // Bottom

        // Texture coordinates
        const auto [tl, tr, to, tu] = ProjectileGrafix[ShotArt].FrameUV(Rect);

        D3DCOLOR Color = 0xFFFFFFFF;

        QUAD2D TriangleStrip;  // DKS - Added local declaration

        // DKS - Altered this code to assign to TriangleStrip directly:
        TriangleStrip.v1.color = TriangleStrip.v2.color = TriangleStrip.v3.color = TriangleStrip.v4.color = Color;

        TriangleStrip.v1.x = l;  // Top left
        TriangleStrip.v1.y = o;
        TriangleStrip.v1.tu = tl;
        TriangleStrip.v1.tv = to;

        TriangleStrip.v2.x = r;  // Top right
        TriangleStrip.v2.y = o;
        TriangleStrip.v2.tu = tr;
        TriangleStrip.v2.tv = to;

        TriangleStrip.v3.x = l;  // Bottom left
        TriangleStrip.v3.y = u;
        TriangleStrip.v3.tu = tl;
        TriangleStrip.v3.tv = tu;

        TriangleStrip.v4.x = r;  // Bottom right
        TriangleStrip.v4.y = u;
        TriangleStrip.v4.tu = tr;
        TriangleStrip.v4.tv = tu;

        // Projectile rotated rendering?
        //
        if (Winkel > -10000.0f) {
            Winkel = static_cast<float>(static_cast<int>(Winkel) % 360);

            // Rotation matrix
            glm::mat4x4 matRot = glm::rotate(glm::mat4x4(1.0f), DegreetoRad[static_cast<int>(Winkel)], glm::vec3(0.0f, 0.0f, 1.0f));

            float mx = ProjectileGrafix[ShotArt].itsXFrameSize / 2.0f;
            float my = ProjectileGrafix[ShotArt].itsYFrameSize / 2.0f;

            glm::mat4x4 matTrans, matTrans2;

            // Translate to the origin
            D3DXMatrixTranslation(&matTrans, -x - mx, -y - my, 0.0f);

            // Undo the transform
            D3DXMatrixTranslation(&matTrans2, x + mx, y + my, 0.0f);

            matWorld = matTrans * matWorld;   // Translate
            matWorld = matRot * matWorld;     // Rotate
            matWorld = matTrans2 * matWorld;  // Translate back to the original position
            g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
            load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif

            DirectGraphics.SetFilterMode(true);
        }

        DirectGraphics.SetTexture(ProjectileGrafix[ShotArt].itsTexIdx);

        // Draw the sprite
        // DKS - Altered to match new QUAD2D strips:
        DirectGraphics.RendertoBuffer(GL_TRIANGLE_STRIP, 2, &TriangleStrip);

        if (Winkel > -10000.0f) {
            // Restore the projection matrix
            matWorld = glm::mat4x4(1.0f);
            g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
            load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif

            DirectGraphics.SetFilterMode(false);
        }

#ifndef NDEBUG
        if (DebugMode == true)
            RenderRect(static_cast<float>(xPos - TileEngine.XOffset + ShotRect[ShotArt].left),
                       static_cast<float>(yPos - TileEngine.YOffset + ShotRect[ShotArt].top),
                       static_cast<float>(ShotRect[ShotArt].right - ShotRect[ShotArt].left),
                       static_cast<float>(ShotRect[ShotArt].bottom - ShotRect[ShotArt].top), 0x88FFFFFF);
#endif  //NDEBUG

    }

    // Electroamp rendering
    else if (ShotArt == BOUNCESHOT1) {
        DirectGraphics.SetColorKeyMode();
        int size = (pParent->CurrentWeaponLevel[2] * 2 + 12);
        if (size < 20)
            size = 20;
        ProjectileGrafix[ShotArt].RenderSpriteScaled(xPos - TileEngine.XOffset + 12.0f - size / 2.0f,
                                                     yPos - TileEngine.YOffset + 12.0f - size / 2.0f, size, size,
                                                     0xFFFFFFFF);
    } else if (ShotArt == ELEKTROPAMPE) {
        const int alpha = std::clamp(static_cast<int>(Counter), 0, 255);
        const int extra = LeftExtension(x, TileEngine.ViewLeft());
        auto &floor = Projectiles.QueueLight(sprite, x - extra, y, D3DCOLOR_RGBA(255, 255, 255, alpha),
                                             RENDERWIDTH + extra, AnimPhase);
        floor.height = 128;
    } else if (ShotArt == FEUERFALLE || ShotArt == SPIDERFIRE || ShotArt == PLAYERFIRE) {
        const auto color = ShotArt == PLAYERFIRE ? D3DCOLOR_RGBA(255, 128, 80, static_cast<int>(Counter))
                                                 : D3DCOLOR_RGBA(255, 192, 128, 192 - AnimPhase * 6);
        const int size = static_cast<int>(AnimPhase * 2.2f + 20.0f);
        Projectiles.QueueLight(sprite, x + 16 - AnimPhase, y + 24 - AnimPhase, color, size, AnimPhase, Winkel);
    } else if (ShotArt == FEUERFALLE_LAVAMANN) {
        const int age = 30 - AnimPhase;
        const int size = static_cast<int>(age * 2.2f + 20.0f);
        Projectiles.QueueLight(sprite, x + 16 - age, y + 24 - age,
                               D3DCOLOR_RGBA(255, 255, 255, 192 - AnimPhase * 6), size, AnimPhase);
    } else if (ShotArt == SMARTBOMB) {
        const int size = (255 - Damage / 2) * 2;
        if (size > 0) {
            Projectiles.QueueLight(sprite, x, y, D3DCOLOR_RGBA(255, 255, 255, Damage / 2), size);
            Projectiles.QueueLight(sprite, x, y, D3DCOLOR_RGBA(255, 255, 255, Damage / 4), size);
        }
    } else if (ShotArt == BLITZBEAM) {
        Projectiles.QueueLight(sprite, x, y, 0xFFFFFFFF, Damage, AnimPhase);
    } else if (ShotArt == SPIDERLASER) {
        const bool charging = AnimCount < beamWarmup;
        const float size = charging ? 10.0f : 210.0f + sin((AnimCount - beamWarmup) * 2.0f) * 10.0f;
        const int alpha = charging ? static_cast<int>(AnimCount / beamWarmup * 255.0f) : 255;
        const int extra = LeftExtension(x, TileEngine.ViewLeft());
        auto &beam = Projectiles.QueueLight(sprite, x - 10 - extra, y - size * 0.5f,
                                            D3DCOLOR_RGBA(255, 255, 255, alpha), (charging ? 480 : 560) + extra);
        beam.height = static_cast<int>(size);
    } else if (ShotArt == BRATKLOPSSHOT) {
        for (int i = 0; i < 2; ++i)
            Projectiles.QueueLight(sprite, x, y, 0x88FFFFFF, 0, 0, (xPos + yPos) * 0.5f);
    }

    if (HasGlow && options_Detail >= DETAIL_HIGH) {
        if (ShotArt == UFOLASER) {
            Projectiles.QueueLight(PartikelGrafix[UFOLASERFLARE], x - 63, y - 30, 0xFFFF22EE, 0, 0, yPos * 0.5f);
        } else if (ShotArt == ELEKTROSCHUSS) {
            Projectiles.QueueLight(Projectiles.LavaFlare, x - 28, y - 28, 0xFFFF22BB, 100);
        } else if (ShotArt == LASERSHOT || ShotArt == LASERSHOT2 ||
                   ShotArt == LASERSHOTBIG || ShotArt == LASERSHOTBIG2) {
            const bool big = ShotArt == LASERSHOTBIG || ShotArt == LASERSHOTBIG2;
            // Each laser frame has a different pivot within its halo.
            float dx = big ? 120.0f : 60.0f;
            float dy = big ? 85.0f : 40.0f;
            switch (static_cast<int>(Winkel)) {
                case 0:
                    if (big) dy = 80.0f;
                    else if (ShotArt == LASERSHOT2) dx = 55.0f;
                    break;
                case 45:
                case 315:
                    break;
                case 90:
                    if (!big) dx = 53.0f;
                    break;
                case 270:
                    dx = big ? 105.0f : 52.0f;
                    break;
                default:
                    DirectGraphics.SetColorKeyMode();
                    return;
            }
            auto &halo = big ? Projectiles.LaserSmokeBig : Projectiles.LaserSmoke;
            Projectiles.QueueLight(halo, x - dx, y - dy, 0xBB1188FF, 0, 0, Winkel);
        } else if (ShotArt == SPREADSHOTBIG || ShotArt == SPREADSHOTBIG2) {
            Projectiles.QueueLight(Projectiles.SpreadShotSmoke, x - 16, y - 18, 0xAAFFFFFF);
        } else if (ShotArt == PFLANZESHOT) {
            Projectiles.QueueLight(Projectiles.SpreadShotSmoke, x - 24, y - 24, 0xAAFFFFFF);
        } else if (ShotArt == SUCHSCHUSS2) {
            Projectiles.QueueLight(Projectiles.LavaFlare, x - 24, y - 24, 0xCC0088FF, 64);
        } else if (ShotArt == WALKER_LASER) {
            constexpr int glowSize = 88;
            Projectiles.QueueLight(Projectiles.LavaFlare, x + 16 - glowSize / 2, y + 1.5f - glowSize / 2,
                                   D3DCOLOR_RGBA(255, 51, 0, 76), glowSize);
        } else if (ShotArt == FETTESPINNESHOT || ShotArt == FETTESPINNESHOT2) {
            Projectiles.QueueLight(Projectiles.SpreadShotSmoke, x - 12, y - 7, 0xFFFF0000);
        } else if (ShotArt == POWERLINE) {
            const bool left = xSpeed < 0.0f;
            Projectiles.QueueLight(Projectiles.PowerlineSmoke, x - (left ? 10 : 28), y, 0xFFFFFFFF, 0, left ? 0 : 1);
        }
    }

    DirectGraphics.SetColorKeyMode();
}

// --------------------------------------------------------------------------------------
// Projectile animating and moving
// --------------------------------------------------------------------------------------

void ProjectileClass::Run() {
    bo = bu = bl = br = 0;

    if (AnimEnde > 0)            // Is animation enabled?
        AnimCount += Timer.sync(1.0f);  // Advance the animation timer

    // Moving
    xSpeed += Timer.sync(xAcc);
    ySpeed += Timer.sync(yAcc);
    xPos += Timer.sync(xSpeed);
    yPos += Timer.sync(ySpeed);

    // Leaving the screen?
    if (ShotArt != FLAMME && ShotArt != ROCKETSPIDER && ShotArt != EVILBLITZ && ShotArt != EVILBLITZ2 &&
        ShotArt != SNOWBOMB && ShotArt != EIERBOMBE &&
        !TileEngine.IsInPlayerViews(xPos - 100.0f, yPos - 100.0f,
                                     xPos + ShotRect[ShotArt].right + 100.0f,
                                     yPos + ShotRect[ShotArt].bottom + 100.0f))
        Damage = 0;

    // Leaving the level?
    if ((ShotArt == FLAMME || ShotArt == SNOWBOMB || ShotArt == EIERBOMBE || ShotArt == EVILBLITZ ||
         ShotArt == EVILBLITZ2) &&
        (yPos > TileEngine.LEVELPIXELSIZE_Y || xPos > TileEngine.LEVELPIXELSIZE_X || yPos < 0 || xPos < 0))
        Damage = 0;

    if (Damage == 0)
        return;

    // Test whether a destructible level style was hit by a player’s projectile and if so, then destroy it
    // and the projectile
    //
    if (!DamagePlayer && ShotArt != BOMBE && ShotArt != BOMBEBIG && ShotArt != SHIELDSPAWNER)
        if (TileEngine.BlockDestroyRechts(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) ||
            TileEngine.BlockDestroyLinks(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) ||
            TileEngine.BlockDestroyOben(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) ||
            TileEngine.BlockDestroyUnten(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt])) {
            // All shots except the beam (and the protective shield, which is also a projectile) explode on
            // the shootable wall
            //
            if (ShotArt != BLITZBEAM && ShotArt != SHIELDSPAWNER) {
                ExplodeShot();
                Damage = 0;
            } else
                TileEngine.CheckDestroyableWalls(xPos, yPos, xSpeed, ySpeed, ShotRect[ShotArt]);
        }

    if (CheckBlock && ShotArt == PHARAOLASER) {
        // Only the core collides. The outer glow overlaps the launcher, so
        // probing all four edges on a stationary frame would destroy the shot.
        const auto &core = ShotRect[PHARAOLASER];
        const float x = TileEngine.ClipWallMotion(xPosOld, xPos, yPosOld, core, true);
        const float y = TileEngine.ClipWallMotion(yPosOld, yPos, x, core, false);
        if (x != xPos)
            (xPos > xPosOld ? br : bl) = BLOCKWERT_WAND;
        if (y != yPos)
            (yPos > yPosOld ? bu : bo) = BLOCKWERT_WAND;
        xPos = x;
        yPos = y;
    } else if (CheckBlock) {
        bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
        bu = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
        bl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
        br = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
    }

    // On collision with level testing (only for bounce-capable shots)
    if (BounceWalls) {
        int DoDamage = 0;

        if ((ySpeed < 0.0f && bo & BLOCKWERT_WAND) || (ySpeed > 0.0f && bu & BLOCKWERT_WAND)) {
            ySpeed *= -1.0f;
            DoDamage = 1;
        }

        if ((xSpeed > 0.0f && br & BLOCKWERT_WAND) || (xSpeed < 0.0f && bl & BLOCKWERT_WAND)) {
            xSpeed *= -1.0f;
            DoDamage = 1;
        }

        if (ShotArt == BOUNCESHOT2 || ShotArt == BOUNCESHOT3 || ShotArt == BOUNCESHOTBIG2 ||
            ShotArt == BOUNCESHOTBIG3) {
            Damage -= DoDamage;

            if (Damage <= 0) {
                SoundManager.StopWave(SOUND::BOUNCESHOT);
                SoundManager.PlayWave(100, 128, 11025, SOUND::BOUNCESHOT);

                ExplodeShot();
            }
        }
    }

    // Treat different shots differently
    switch (ShotArt) {
        case SKELETOR_SHOT:
        case SPREADSHOT:   // The scatter shot (exploded on the wall)
        case SPREADSHOT2:  // The scatter shot (exploded on the wall)
        case SPREADSHOTBIG:
        case SPREADSHOTBIG2: {
            if ((TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_WAND &&
                 ySpeed > 0.0f) ||
                bo & BLOCKWERT_WAND || bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND) {
                Damage = 0;

                SoundManager.StopWave(SOUND::SPREADHIT);
                SoundManager.PlayWave(50, 128, SDL_rand(2000) + 11025, SOUND::SPREADHIT);
                ExplodeShot();
            }
        } break;

        case LASERSHOT:   // The laser (exploded only on the wall, not on the enemy)
        case LASERSHOT2:  // The laser (exploded only on the wall, not on the enemy)
        case LASERSHOTBIG:
        case LASERSHOTBIG2: {
            if (AnimPhase > AnimEnde)
                AnimPhase = 0;

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case BOUNCESHOT1:  // The Bounce Explodes on the Wall
        case BOUNCESHOTBIG1: {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bu & BLOCKWERT_WAND || bo & BLOCKWERT_WAND) {
                if (BounceWalls) {
                    Damage -= 3;

                    if (xSpeed == 0.0f || ySpeed == 0.0f)
                        ySpeed = xSpeed;

                    if (Damage <= 0)
                        ExplodeShot();
                } else {
                    ExplodeShot();
                    Damage = 0;
                }
            }
        } break;

        case BOUNCESHOT2:  // The middle bounce only explodes if it splits again
        case BOUNCESHOTBIG2: {
            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] >= 3 &&
                (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bu & BLOCKWERT_WAND || bo & BLOCKWERT_WAND)) {
                if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] >= 5) {
                    ExplodeShot();
                    Damage = 0;
                }
            }

        } break;

        case POWERLINE:  // The Powerline (exploded on the wall)
        {
            if ((xSpeed < 0.0f && bl & BLOCKWERT_WAND) || (xSpeed > 0.0f && br & BLOCKWERT_WAND)) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case FLAMME:  // Flame splitter also explodes on the wall
        {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND ||
                TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_WAND ||
                TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_PLATTFORM) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case CANONBALL:     // Gun turret gunball
        case SUCHSCHUSS:    // Cannon ball of the ceiling tower
        case SUCHSCHUSS2:   // Blue projectile of the Giant Wasp
        case WALKER_LASER:  // Walker lasers
        case SPIDER_LASER:  // Spider lasers
        case SPIDERSLOW: {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND ||
                TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case FIREBALL: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                AnimCount = 0.1f;
                PartikelSystem.PushPartikel(xPos, yPos + 10 + GetRandom(5), FIREBALL_SMOKE);
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bu & BLOCKWERT_WAND || bo & BLOCKWERT_WAND) {
                ExplodeShot();
                Damage = 0;
            }
        } break;

        case FIREBALL_BIG: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                AnimCount = 0.1f;

                for (int i = 0; i < 4; i++)
                    PartikelSystem.PushPartikel(xPos + 10 + GetRandom(20), yPos + 10 + GetRandom(20), FIREBALL_SMOKE);
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bu & BLOCKWERT_WAND || bo & BLOCKWERT_WAND) {
                ExplodeShot();
                Damage = 0;
            }
        } break;

        case FIREBALL_BOMB: {
            Winkel += Timer.sync(100.0f);
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                AnimCount = 1.0f;

                PartikelSystem.PushPartikel(xPos, yPos, SMOKEBIG);

                for (int i = 0; i < 5; i++)
                    PartikelSystem.PushPartikel(xPos + GetRandom(50), yPos + GetRandom(50), FUNKE);
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bu & BLOCKWERT_WAND || bo & BLOCKWERT_WAND) {
                ExplodeShot();
                Damage = 0;
            }
        } break;

        case SPIDERLASER: {
            AnimCount += Timer.sync(2.5f);

            // Particulates fly
            if (AnimCount > beamWarmup)
                AnimSpeed -= Timer.sync(1.0f);

            if (AnimSpeed < 0.0f) {
                AnimSpeed = 0.25f;
                PartikelSystem.PushPartikel(xPos + 460, yPos + (GetRandom(170) - 90), LILA3);

                if (AnimPhase > 0) {
                    AnimPhase = 0;
                    SoundManager.PlayWave(100, 128, 12000, SOUND::SPIDERLASER);
                    SoundManager.PlayWave(100, 128, 8000, SOUND::LILA);
                    SoundManager.StopWave(SOUND::BEAMLOAD2);
                }
            }

            if (AnimCount > 140.0f) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case SPIDERSHOT: {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND ||
                TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case SPIDERSHOT2: {
            AnimCount -= Timer.sync(1.0f);
            if (AnimCount <= 0.0f) {
                AnimCount = 0.3f;
                PartikelSystem.PushPartikel(xPos + 12, yPos + 12, LILA);
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND ||
                TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case TURRIEXTRAWURST:
        case GOLEMSCHUSS:  // Search shot of the Golem
        {
            if (ShotArt == GOLEMSCHUSS) {
                if ((yAcc > 0.0f && ySpeed > Counter) || (yAcc < 0.0f && ySpeed < -Counter))
                    yAcc *= -1.0f;
            } else {
                if (Counter > 0.0f) {
                    Counter -= Timer.sync(1.0f);

                    if (ySpeed >= 0.0f)
                        ySpeed = 0.0f;

                } else {
                    if (yAcc != 0.0f) {
                        PlayerClass *pAim;
                        yAcc = 0.0f;

                        if (pParent == nullptr)
                            pAim = ChooseAim();
                        else
                            pAim = pParent;

                        // DKS - Converted to float:
                        float absx = pAim->xpos + 35 - xPos;  // Horizontal displacement
                        float absy = pAim->ypos + 40 - yPos;  // Vertical displacement

                        // DKS - Converted to float:
                        float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                        speed = speed * 35;                                     // Use four times the speed

                        absx = speed * absx;  // Set both velocity components
                        absy = speed * absy;  // (xSpeed*ySpeed is 4)

                        xSpeed = absx;
                        ySpeed = absy;
                    }
                }
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case ROTZSHOT: {
            Counter -= Timer.sync(1.0f);

            if (Counter <= 0.0f) {
                Counter = 0.1f;
                PartikelSystem.PushPartikel(xPos + 4.0f, yPos, PHARAOSMOKE);
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND)  // ||
            // bu & BLOCKWERT_PLATTFORM
            {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case BOMBE:
        case BOMBEBIG: {
            bu = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);

            bool fahrstuhlunten = false;
            if (TileEngine.IsElevatorLevel && yPos + ShotRect[ShotArt].bottom + 4 > g_Fahrstuhl_yPos)
                fahrstuhlunten = true;

            // No ground? Then fall down
            //
            if (!(bu & BLOCKWERT_WAND) && !(bu & BLOCKWERT_PLATTFORM) && !fahrstuhlunten) {
                yAcc = 8.0f;
            }

            // Limiting speed
            //
            if (ySpeed > 40.0f)
                ySpeed = 40.0f;

            // ricochet on the wall
            //
            if ((xSpeed < 0.0f && bl & BLOCKWERT_WAND) || (xSpeed > 0.0f && br & BLOCKWERT_WAND))
                xSpeed *= -1.0f;

            // Does it fall down?
            if (ySpeed > 0.0f) {
                // Bounce on the ground
                //
                if (bu & BLOCKWERT_WAND || bu & BLOCKWERT_PLATTFORM || fahrstuhlunten) {
                    ySpeed *= -0.75f;

                    // ricochet laterally on the slope
                    //
                    if (bl & BLOCKWERT_SCHRAEGE_L)
                        xSpeed = 10.0f;
                    if (br & BLOCKWERT_SCHRAEGE_R)
                        xSpeed = -10.0f;
                }
            }

            if (AnimPhase == AnimEnde) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case FEUERFALLE:
        case FEUERFALLE_LAVAMANN: {
            Winkel += Timer.sync(10.0f);
            if (AnimPhase >= 29) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case GOLEMSAEULE: {
            // Counter counting down
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f) {
                AnimCount = 13.0f;

                SoundManager.PlayWave(100, 128, 11025, SOUND::FEUERFALLE);

                for (int i = 0; i < 25; i++)
                    Projectiles.PushProjectile(xPos, yPos + i * 5.0f, FEUERFALLE);
            }
        } break;

        case SPIDERFIRE: {
            Winkel += Timer.sync(10.0f);
            if (AnimPhase >= 29) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case ELEKTROSCHUSS: {
            Counter -= Timer.sync(100.0f);

            if (Counter < 750.0f) {
                xAcc = -6.0f;
                yAcc = -5.0f;

                if (xSpeed < -25.0f)
                    xSpeed = -25.0f;

                if (ySpeed < 4.0f)
                    ySpeed = 4.0f;
            }

            if (Counter < 350.0f) {
                yAcc = 7.0f;
                xAcc = 1.0f;
            }

            if (Counter <= -150.0f) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case ELEKTROPAMPE: {
            if (AnimPhase > AnimEnde)
                AnimPhase = 0;

            Counter -= Timer.sync(70.0f);

            if (Counter <= 0.0f)
                Damage = 0;

            OwnDraw = true;
        } break;

        case PLAYERFIRE: {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                xSpeed = ySpeed = xAcc = yAcc = 0.0f;
            }

            if (AnimPhase > 10)
                Counter -= Timer.sync(50.0f);

            Winkel += Timer.sync(10.0f);
            if (AnimPhase >= 29 || Counter <= 0.0f) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case KRABBLERLASER1: {
            if (bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case KRABBLERLASER2: {
            if (br & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case KRABBLERLASER3: {
            if (bl & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case PHARAOLASER: {
            ySpeed = std::clamp(ySpeed, -20.0f, 20.0f);

            // Follow the player
            if (pParent->ypos + 40 < yPos + 24)
                yAcc = -5.0f;
            else if (pParent->ypos + 40 > yPos + 24)
                yAcc = 5.0f;

            for (int i = 0; i < static_cast<int>(200.0 * Timer.getElapsed()) + 1; i++)
                PartikelSystem.PushPartikel(xPos + 18, yPos + 18, PHARAOSMOKE);

            if (bu & BLOCKWERT_WAND && ySpeed > 0.0f)
                ySpeed *= -1;

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case ROCKETSPIDER: {
            // Creating a flame
            for (int i = 0; i < static_cast<int>(200.0 * Timer.getElapsed()) + 1; i++) {
                switch (AnimPhase) {
                    case 0: {
                        PartikelSystem.PushPartikel(xPos + 33.0f, yPos + 70.0f, ROCKETSMOKE);
                    } break;

                    case 4: {
                        PartikelSystem.PushPartikel(xPos + 33.0f, yPos - 2.0f, ROCKETSMOKE);
                    } break;
                }
            }

            // Counter runzer tell when the rocket from above down on the player
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f && AnimPhase == 0) {
                AnimPhase = 4;
                ySpeed = -ySpeed;
                xPos = pParent->xpos;
            }

            if (bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case ROCKETWERFER: {
            // Rocket still flying down or up
            if (xSpeed == 0.0f) {
                // At the right altitude with the player? Then fly sideways
                if (yPos > pParent->ypos + pParent->CollideRect.top &&
                    yPos < pParent->ypos + pParent->CollideRect.bottom) {
                    if (ySpeed < 0)
                        yAcc = 5.0f;
                    else
                        yAcc = -5.0f;

                    if (AnimPhase == 0) {
                        xSpeed = -10.0f;
                        xAcc = -5.0f;
                    } else {
                        xSpeed = 10.0f;
                        xAcc = 5.0f;
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::ROCKET);
                }
            }

            else

            {
                // Creating a flame
                for (int i = 0; i < static_cast<int>(200.0 * Timer.getElapsed()) + 1; i++) {
                    switch (AnimPhase) {
                        case 0: {
                            PartikelSystem.PushPartikel(xPos + 40.0f, yPos, ROCKETSMOKE);
                        } break;

                        case 1: {
                            PartikelSystem.PushPartikel(xPos, yPos, ROCKETSMOKE);
                        } break;
                    }
                }

                // Just flying
                if (yAcc < 0)
                    if (ySpeed < 0)
                        ySpeed = yAcc = 0.0f;
                if (yAcc > 0)
                    if (ySpeed > 0)
                        ySpeed = yAcc = 0.0f;
            }

            // Wall hit
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case TORPEDO: {
            // Follow the player
            if (yPos + 5 < pParent->ypos + 45)
                yAcc = 2.0f;
            if (yPos + 5 > pParent->ypos + 45)
                yAcc = -2.0f;

            ySpeed = std::clamp(ySpeed, -10.0f, 10.0f);

            // Blubbers
            AnimCount -= Timer.sync(1.0f);
            if (AnimCount < 0) {
                AnimCount += 0.5f;

                switch (AnimPhase) {
                    case 0: {
                        PartikelSystem.PushPartikel(xPos + 30.0f, yPos, BUBBLE);
                    } break;

                    case 1: {
                        PartikelSystem.PushPartikel(xPos, yPos, BUBBLE);
                    } break;
                }
            }

            // Wall hit
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case EVILBLITZ: {
            for (int i = 0; i < static_cast<int>(200.0 * Timer.getElapsed()) + 1; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(50)),
                                            yPos + 60.0f + static_cast<float>(GetRandom(20)), EVILFUNKE);

            if (ySpeed < -45.0f) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case EVILBLITZ2: {
            if (bu & BLOCKWERT_WAND && ySpeed > 0.0f) {
                ySpeed = 0.0f;
                AnimEnde = 0;
                AnimPhase = 0;
                AnimCount = 255.0f;

                SoundManager.PlayWave(100, 128, 11025, SOUND::BLITZHIT);
            }

            if (ySpeed == 0.0f) {
                AnimCount -= Timer.sync(40.0f);
                if (AnimCount < 0.0f) {
                    Damage = 0;
                    ExplodeShot();
                }
            }
        } break;

        case BLITZBEAM: {
            if (Damage > 0)
                Counter -= Timer.sync(1.0f);

            if (Counter <= 0.0f) {
                Counter = 0.1f;

                PartikelSystem.PushPartikel(xPos + static_cast<float>(Damage / 2 + 1 + GetRandom(3)),
                                            yPos + static_cast<float>(Damage / 2 + 1 + GetRandom(3)),
                                            BEAMSMOKE);

                PartikelSystem.PushPartikel(xPos + static_cast<float>(Damage / 2 - 2 + GetRandom(3)),
                                            yPos + static_cast<float>(Damage / 2 - 6 + GetRandom(3)),
                                            BEAMSMOKE2);
            }

            // Hitting the wall?
            //
            // DKS - Fixed indentation / replaced commas with semicolons on first two lines here:
            ShotRect[BLITZBEAM].left = Damage / 4;
            ShotRect[BLITZBEAM].top = Damage / 4;
            ShotRect[BLITZBEAM].right = ShotRect[BLITZBEAM].left + (Damage / 2);
            ShotRect[BLITZBEAM].bottom = ShotRect[BLITZBEAM].top + (Damage / 2);

            bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
            bu = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
            bl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
            br = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                // if (Damage > 200.0f)
                //	ShakeScreen((float)Damage / 20.0f);

                ExplodeShot();
            }
        } break;

        case EISZAPFENSHOT:
        case UFOLASER:
        case STELZLASER:
        case PFLANZESHOT:
        case BRATKLOPSSHOT:
        case DRONEBULLET:
        case SCHLEIMSHOT:
        case LAFASSSHOT:
        case BLUEBOMB: {
            // Wall hit
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case SKELETORGRANATE: {
            // Calculate angle of rotation from speed
            // DKS - Converted to float, new Rad/Deg macros:
            // float w = 90 + static_cast<float>(atan(ySpeed / xSpeed) * 360.0f / (static_cast<float>(M_PI) * 2));
            Winkel = 90.0f + RadToDeg(atanf(ySpeed / xSpeed));

            if (xSpeed < 0.0f)
                Winkel = Winkel + 180.0f;

            // Soil hit? Stop then
            if (bu & BLOCKWERT_WAND) {
                xSpeed = 0.0f;
                ySpeed = 0.0f;
                xAcc = 0.0f;
                yAcc = 0.0f;
                Winkel = 180.0f;
            }

            Counter -= Timer.sync(2.0f);

            if (Counter <= 0.0f) {
                if (!(bu & BLOCKWERT_WAND)) {
                    if (xSpeed > 0.0f)
                        PartikelSystem.PushPartikel(xPos - 5, yPos - 5, SMOKE);
                    else
                        PartikelSystem.PushPartikel(xPos - 5, yPos, SMOKE);
                }

                Counter = 1.0f;
                Damage--;

                if (Damage <= 0)
                    ExplodeShot();
            }
        } break;

        case FLUGLASER: {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND ||
                bu & BLOCKWERT_PLATTFORM) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case ARCSHOT: {
            // Smoke producing
            AnimCount -= Timer.sync(1.0f);
            if (AnimCount <= 0.0f) {
                PartikelSystem.PushPartikel(xPos - 2, yPos - 2, ROCKETSMOKEBLUE);
                AnimCount = 0.1f;
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND ||
                bu & BLOCKWERT_PLATTFORM) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case SNOWBOMB: {
            // Smoke producing
            //			for (int i=0; i < static_cast<int>(50 * Timer.getElapsed())+1; i++)
            //				PartikelSystem.PushPartikel(xPos - 2, yPos - 2, ROCKETSMOKEBLUE);

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND ||
                bu & BLOCKWERT_PLATTFORM) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case SNOWBOMBSMALL: {
            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND ||
                bu & BLOCKWERT_PLATTFORM) {
                // Wrought hops
                //
                if (ySpeed > 0.0f)
                    ySpeed = -ySpeed / 1.5f;

                // Until no more goes ;
                //
                if (ySpeed > -0.5f) {
                    Damage = 0;
                    ExplodeShot();
                }
            }
        } break;

        case FETTESPINNESHOT:
        case FETTESPINNESHOT2: {
            if (AnimPhase > AnimEnde)
                AnimPhase = 0;

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case EIERBOMBE: {
            // To the left or to the right?

            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = AnimCount - AnimSpeed;  // Reset the counter

                // left-handed
                if (xSpeed < 0.0f) {
                    AnimPhase--;        // Advance to the next animation frame
                    if (AnimPhase < 0)  // Has the animation finished?
                    {
                        // DKS - off-by-one error:
                        // DKS - TODO double check I got this right
                        // AnimPhase = 19;
                        // AnimEnde  = 20;
                        AnimPhase = 18;
                        AnimEnde = 19;
                    }
                }

                // Right-handed
                else {
                    AnimPhase++;               // Advance to the next animation frame
                    if (AnimPhase > AnimEnde)  // Has the animation finished?
                    {
                        AnimPhase = 0;
                        AnimEnde = 19;
                    }
                }
            }

            // The bullet falls off?
            //
            if (ySpeed > 30.0f)  // Maximum falling speed
                ySpeed = 30.0f;

            if (!(bu & BLOCKWERT_WAND) && !(bu & BLOCKWERT_PLATTFORM) && ySpeed == 0.0f) {
                ySpeed = 0.0f;
                yAcc = 4.0f;
            }

            // Bullet hops off on the ground?
            //
            if (ySpeed > 0.0f && (bu & BLOCKWERT_WAND || bu & BLOCKWERT_PLATTFORM)) {
                ySpeed *= -0.75f;

                if (ySpeed > -1.0f) {
                    ySpeed = 0.0f;
                    yAcc = 0.0f;

                    // DKS - This statement had no effect, since default parameter 'resolv' is false,
                    //      so I disabled it:
                    // TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]);
                }
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }

        } break;

        case EVILROUND1: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                // Smoke producing
                for (int i = 0; i < 2; i++)
                    PartikelSystem.PushPartikel(xPos - 2.0f, yPos - 2.0f, EVILROUNDSMOKE);

                AnimCount += 0.1f;
            }

            if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bo & BLOCKWERT_WAND || bu & BLOCKWERT_WAND ||
                bu & BLOCKWERT_PLATTFORM) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        case SMARTBOMB: {
            AnimCount += Timer.sync(32.0f);
            xPos -= Timer.sync(32.0f);
            yPos -= Timer.sync(32.0f);
            if (AnimCount > 256.0f)
                AnimCount = 256.0f;

            Damage = static_cast<int>(255.0f - AnimCount) * 2;
        } break;

        case GRENADE: {
            // Smoking
            //
            AnimCount -= Timer.sync(1.0f);

            while (AnimCount <= 0.0f) {
                AnimCount += 0.1f;
                PartikelSystem.PushPartikel(xPos - 4.0f, yPos - 4.0f + static_cast<float>(GetRandom(3)), SMOKE2);
            }

            if (TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, ShotRect[ShotArt]) & BLOCKWERT_WAND ||
                bo & BLOCKWERT_WAND || bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND) {
                Damage = 0;
                ExplodeShot();
            }
        } break;

        // The satellite that generates the shield is always moving in circles around the player, and
        // because the position is always recalculated, xspeed and yspeed are not needed, so they can be
        // misused.
        // to store the current rotation (xspeed) and the counter for the shield particles (yspeed)
        //
        case SHIELDSPAWNER: {
            // Sign to circle around players
            if (pParent->Blickrichtung == DirectionEnum::LINKS)
                ySpeed += Timer.sync(0.5f);
            else
                ySpeed -= Timer.sync(0.5f);

            // Checking borders
            if (ySpeed > TWO_PI)
                ySpeed -= TWO_PI;
            if (ySpeed < 0.0f)
                ySpeed += TWO_PI;

            if (pParent->Handlung != PlayerActionEnum::RADELN &&
                    pParent->Handlung != PlayerActionEnum::RADELN_FALL) {
                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // xPos = float (pParent->xpos + 28 + sin (ySpeed) * 40);
                // yPos = float (pParent->ypos + 38 + cos (ySpeed) * 40);
                xPos = pParent->xpos + 28.0f + sin_rad(ySpeed) * 40.0f;
                yPos = pParent->ypos + 38.0f + cos_rad(ySpeed) * 40.0f;
            } else {
                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // xPos = float (pParent->xpos + 28 + sin (ySpeed) * 30);
                // yPos = float (pParent->ypos + 55 + cos (ySpeed) * 30);
                xPos = pParent->xpos + 28.0f + sin_rad(ySpeed) * 30.0f;
                yPos = pParent->ypos + 55.0f + cos_rad(ySpeed) * 30.0f;
            }

            // Shield particles spawn
            xSpeed -= Timer.sync(1.0f);

            if (xSpeed < 0.0f) {
                xSpeed = 0.1f;
                PartikelSystem.PushPartikel(xPos, yPos, SHIELD, pParent);
            }

            // Do Spawners Disappear?
            if (pParent->Shield <= 0.0f) {
                ExplodeShot();
                Damage = 0;
            }

        } break;

        default:
            break;
    }

    if (Damage <= 0)
        return;

    // Use this shot's current size for both player and enemy collisions.
    // The shared rectangle may still belong to another beam.
    UpdateCollisionRect();

    // Did an enemy shoot hit the player?
    // bool coll1 = false;
    // bool coll2 = false;

    for (int p = 0; p < NUMPLAYERS; p++)
        if (DamagePlayer && (ShotArt != SPIDERLASER || AnimCount >= beamWarmup) &&
            SpriteCollision(xPos, yPos, ShotRect[ShotArt], Player[p].xpos, Player[p].ypos, Player[p].CollideRect)) {
            // Shots that pass through the player
            if (!ExplodeOnImpact)
                Player[p].DamagePlayer(Timer.sync(Damage));

            // Shots that disappear when touched
            else {
                Player[p].DamagePlayer(static_cast<float>(Damage));

                ExplodeShot();  // Projectile Exploding
                Damage = 0;     // and make them disappear
            }
        }

    // Both panes display the same frame, including while the console pauses the game.
    if (ShotArt != EIERBOMBE && AnimEnde > 0 && AnimCount > AnimSpeed) {
        AnimCount -= AnimSpeed;
        if (++AnimPhase > AnimEnde)
            AnimPhase = 0;
    }

    // Secure old position
    xPosOld = xPos;
    yPosOld = yPos;
}

// --------------------------------------------------------------------------------------
// Explode projectile and create particles
// Collision with Level or enemy
// --------------------------------------------------------------------------------------

void ProjectileClass::ExplodeShot() {
    // Each projectile generates different particles when it explodes
    switch (ShotArt) {
        case FIREBALL: {
            SoundManager.PlayWave(80, 128, 15000 + SDL_rand(2000), SOUND::EXPLOSION1);
            PartikelSystem.PushPartikel(xPos, yPos, SHOTFLARE);

            for (int i = 0; i < 4; i++) {
                PartikelSystem.PushPartikel(xPos + 5.0f + static_cast<float>(GetRandom(20)),
                                            yPos + 5.0f + static_cast<float>(GetRandom(10)), FUNKE);
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                            yPos - 5.0f + static_cast<float>(GetRandom(10)), SMOKE);
                PartikelSystem.PushPartikel(xPos + 5.0f + static_cast<float>(GetRandom(20)),
                                            yPos + 5.0f + static_cast<float>(GetRandom(10)), LASERFUNKE2);
            }

            PartikelSystem.PushPartikel(xPos - 10.0f, yPos, EXPLOSION_MEDIUM2);
        } break;

        case FIREBALL_BIG: {
            SoundManager.PlayWave(80, 128, 10000 + SDL_rand(2000), SOUND::EXPLOSION1);
            PartikelSystem.PushPartikel(xPos, yPos, SHOTFLARE);

            for (int i = 0; i < 4; i++) {
                PartikelSystem.PushPartikel(xPos + 5.0f + static_cast<float>(GetRandom(20)),
                                            yPos + 5.0f + static_cast<float>(GetRandom(10)), FUNKE);
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                            yPos - 5.0f + static_cast<float>(GetRandom(10)), SMOKEBIG);
                PartikelSystem.PushPartikel(xPos + 5.0f + static_cast<float>(GetRandom(20)),
                                            yPos + 5.0f + static_cast<float>(GetRandom(10)), LASERFUNKE2);
            }

            PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 20.0f, EXPLOSION_BIG);
        } break;

        case FIREBALL_BOMB: {
            SoundManager.PlayWave(80, 128, 10000 + SDL_rand(2000), SOUND::EXPLOSION1);

            for (int i = 0; i < 2; i++)
                PartikelSystem.PushPartikel(xPos - 30.0f, yPos - 20.0f, EXPLOSIONFLARE);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(20)),
                                            yPos - 5.0f + static_cast<float>(GetRandom(10)), SMOKEBIG);

            for (int i = 0; i < 8; i++)
                Projectiles.PushProjectile(xPos - 20.0f + static_cast<float>(GetRandom(30)),
                                           yPos + 20.0f + static_cast<float>(GetRandom(30)), FEUERFALLE);

        } break;

        case ROTZSHOT: {
            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::SPREADHIT);
            PartikelSystem.PushPartikel(xPos, yPos, SHOTFLARE);

            for (int i = 0; i < 4; i++) {
                PartikelSystem.PushPartikel(xPos - 5.0f + static_cast<float>(GetRandom(10)),
                                            yPos - 5.0f + static_cast<float>(GetRandom(10)), FUNKE);
                PartikelSystem.PushPartikel(xPos - 5.0f + static_cast<float>(GetRandom(10)),
                                            yPos - 5.0f + static_cast<float>(GetRandom(10)), LASERFUNKE2);
            }
        } break;

        case DIAMONDSHOT: {
            PartikelSystem.PushPartikel(xPos, yPos, DIAMANTCOLLECTED);
            SoundManager.PlayWave(50, 128, 11025, SOUND::EXPLOSION1);
            SoundManager.PlayWave(100, 128, 11025, SOUND::COLLECT);
        } break;

        case SKELETOR_SHOT: {
            PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 5.0f, SHOTFLARE);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f, yPos + 10.0f, FUNKE);

            if (GetRandom(3) == 0)
                for (int i = 0; i < 3; i++)
                    if (GetRandom(2) == 0)
                        PartikelSystem.PushPartikel(xPos + 10.0f, yPos + 5.0f, LONGFUNKE);
        } break;

        case SPREADSHOT:
        case SPREADSHOT2: {
            PartikelSystem.PushPartikel(xPos, yPos, SHOTFLARE);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 5.0f, FUNKE);

            if (GetRandom(3) == 0)
                for (int i = 0; i < 3; i++)
                    if (GetRandom(2) == 0)
                        // DKS - Fixed yPos offset here. If you turned off drawing of front
                        //      and back overlay tiles, you could see that many of these
                        //      particles were getting trapped in the wall, especially when
                        //      firing directly upwards and hence were never seen at all.
                        // PartikelSystem.PushPartikel(xPos+5, yPos-15, LONGFUNKE);
                        PartikelSystem.PushPartikel(xPos + 5, yPos + 5, LONGFUNKE);
        } break;

        case SPREADSHOTBIG:
        case SPREADSHOTBIG2: {
            SoundManager.PlayWave(50, 128, SDL_rand(2000) + 11025, SOUND::SPREADHIT);
            for (int i = 0; i < 8; i++)
                PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 5.0f, FUNKE);

            for (int i = 0; i < 3; i++)
                PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 5.0f, LONGFUNKE);
        } break;

        case LASERSHOT:
        case LASERSHOT2: {
            PartikelSystem.PushPartikel(xPos - 50.0f, yPos - 30.0f, LASERFLARE);

            for (int i = 0; i < 3; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f, yPos + 5.0f, LASERFUNKE);

            if (xSpeed > 0.0f)
                PartikelSystem.PushPartikel(xPos + 25.f, yPos + 8.0f, BLUE_EXPLOSION);
            else
                PartikelSystem.PushPartikel(xPos - 5.f, yPos + 8.0f, BLUE_EXPLOSION);
        } break;

        case LASERSHOTBIG:
        case LASERSHOTBIG2: {
            for (int i = 0; i < 8; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(70)),
                                            yPos + 5.0f, LASERFUNKE);

            if (xSpeed > 0.0f)
                for (int i = 0; i < 5; i++)
                    PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(70)),
                                                yPos - 10.0f + static_cast<float>(GetRandom(20)), BLUE_EXPLOSION);
            else
                for (int i = 0; i < 5; i++)
                    PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(20)),
                                                yPos - 10.0f + static_cast<float>(GetRandom(20)), BLUE_EXPLOSION);
        } break;

        case BOUNCESHOT1: {
            PartikelSystem.PushPartikel(xPos + 4.0f, yPos + 4.0f, SHOTFLARE2);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos + 8.0f, yPos + 8.0f, FUNKE2);

            // Splits?
            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] > 2) {
                if (bl & BLOCKWERT_WAND) {
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                } else if (br & BLOCKWERT_WAND) {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                } else if (bo & BLOCKWERT_WAND) {
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                } else {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 4.0f - Timer.sync(xSpeed), yPos + 4.0f - Timer.sync(ySpeed), BOUNCESHOT2, pParent);
                }
            }

        } break;

        case BOUNCESHOT2: {
            SoundManager.StopWave(SOUND::BOUNCESHOT);
            SoundManager.PlayWave(100, 128, 11025, SOUND::BOUNCESHOT);

            PartikelSystem.PushPartikel(xPos, yPos, SHOTFLARE2);

            for (int i = 0; i < 2; i++)
                PartikelSystem.PushPartikel(xPos + 8.0f, yPos + 8.0f, FUNKE2);

            // Splits?
            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] >= 5) {
                if (bl & BLOCKWERT_WAND) {
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                } else if (br & BLOCKWERT_WAND) {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                } else if (bo & BLOCKWERT_WAND) {
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                } else {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 3.0f - Timer.sync(xSpeed), yPos + 3.0f - Timer.sync(ySpeed), BOUNCESHOT3, pParent);
                }
            }

        } break;

        case BOUNCESHOT3: {
            SoundManager.StopWave(SOUND::BOUNCESHOT);
            SoundManager.PlayWave(100, 128, 11025, SOUND::BOUNCESHOT);

            for (int i = 0; i < 3; i++)
                PartikelSystem.PushPartikel(xPos + 4.0f, yPos + 4.0f, FUNKE2);

        } break;

        case BOUNCESHOTBIG1: {
            SoundManager.StopWave(SOUND::BOUNCESHOT);
            SoundManager.PlayWave(100, 128, 11025, SOUND::BOUNCESHOT);

            PartikelSystem.PushPartikel(xPos - 32.0f, yPos - 32.0f, EXPLOSIONFLARE);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos + 8.0f, yPos + 8.0f, FUNKE2);

            // Splits?
            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] > 2) {
                if (bl & BLOCKWERT_WAND) {
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                } else if (br & BLOCKWERT_WAND) {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                } else if (bo & BLOCKWERT_WAND) {
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                } else {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG2, pParent);
                }
            }

        } break;

        case BOUNCESHOTBIG2: {
            SoundManager.StopWave(SOUND::BOUNCESHOT);
            SoundManager.PlayWave(100, 128, 11025, SOUND::BOUNCESHOT);

            PartikelSystem.PushPartikel(xPos - 32.0f, yPos - 32.0f, EXPLOSIONFLARE);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos + 8.0f, yPos + 8.0f, FUNKE2);

            // Splits?
            if (pParent->CurrentWeaponLevel[pParent->SelectedWeapon] >= 5) {
                if (bl & BLOCKWERT_WAND) {
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                } else if (br & BLOCKWERT_WAND) {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                } else if (bo & BLOCKWERT_WAND) {
                    WinkelUebergabe = 225;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                    WinkelUebergabe = 135;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                } else {
                    WinkelUebergabe = 315;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                    WinkelUebergabe = 45;
                    Projectiles.PushProjectile(xPos + 8.0f - Timer.sync(xSpeed), yPos + 8.0f - Timer.sync(ySpeed), BOUNCESHOTBIG3, pParent);
                }
            }

        } break;

        case CANONBALL:
        case SUCHSCHUSS: {
            SoundManager.PlayWave(25, 128, 11025, SOUND::SPREADHIT);
            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 5.0f, FUNKE);

            PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 10.0f, SMOKE);
        } break;

        case SPIDERSHOT:
        case SPIDERSHOT2:
        case SPIDERSLOW: {
            for (int i = 0; i < 10; i++)
                PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(40)),
                                            yPos - 10.0f + static_cast<float>(GetRandom(40)), LILA2);

            PartikelSystem.PushPartikel(xPos - 40.0f, yPos - 40.0f, EXPLOSIONFLARE2);
        } break;

        case ELEKTROSCHUSS: {
            SoundManager.PlayWave(100, 128, 6000, SOUND::BLITZENDE);
            SoundManager.PlayWave(100, 128, 6000, SOUND::BLITZENDE);
            SoundManager.PlayWave(100, 128, 9000, SOUND::BLITZENDE);
            SoundManager.PlayWave(100, 128, 9000, SOUND::BLITZENDE);

            Projectiles.PushProjectile(TileEngine.XOffset - 60.0f, TileEngine.YOffset + RENDERHEIGHT - 128.0f, ELEKTROPAMPE);
        } break;

            /*
                    case SPIDERSHOT :
                    {
                        //Projectiles.PushProjectile(xPos, yPos, SPIDERSHOT3);
                    } break;
            */

        case SUCHSCHUSS2: {
            // The drone fires in pairs. One impact sound is enough when they land together.
            if (!SoundManager.WaveIsPlaying(SOUND::FUNKE2) && !SoundManager.WaveIsPlaying(SOUND::FUNKE3))
                SoundManager.PlayWave(25, 128, 11025, GetRandom(2) ? SOUND::FUNKE2 : SOUND::FUNKE3);

            PartikelSystem.PushPartikel(xPos - 50.0f, yPos - 50.0f, LASERFLARE);

            for (int i = 0; i < 10; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(12), yPos + GetRandom(12), LASERFUNKE);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos - 4.0f + GetRandom(8), yPos - 4.0f + GetRandom(8), SMOKE3);
        } break;

        case TURRIEXTRAWURST:
        case GOLEMSCHUSS: {
            SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION3);

            for (int i = 0; i < 40; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(35), yPos + GetRandom(35), FUNKE2);
        } break;

        case WALKER_LASER:
        case SPIDER_LASER: {
            SoundManager.PlayWave(25, 128, 11025, SOUND::SPREADHIT);
            for (int i = 0; i < 8; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f, yPos, FUNKE);
        } break;

        case PHARAOLASER: {
            for (int i = 0; i < 50; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(48) - 6.0f, yPos + GetRandom(48) - 6.0f, PHARAOSMOKE);
        } break;

        case ROCKET:
        case ROCKETSPIDER: {
            PartikelSystem.PushPartikel(xPos + 8, yPos + 8, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 100; i++) {
                PartikelSystem.PushPartikel(xPos + GetRandom(55) + 10.0f - 6.0f, yPos + GetRandom(55) + 10.0f - 6.0f, ROCKETSMOKE);
                PartikelSystem.PushPartikel(xPos + GetRandom(35) + 20.0f - 6.0f, yPos + GetRandom(35) + 20.0f - 6.0f, ROCKETSMOKE);
            }

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case ROCKETWERFER: {
            PartikelSystem.PushPartikel(xPos + 8, yPos - 20, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 75; i++) {
                PartikelSystem.PushPartikel(xPos + GetRandom(40) + 18.0f, yPos + GetRandom(40) - 20.0f, ROCKETSMOKE);
                PartikelSystem.PushPartikel(xPos + GetRandom(20) + 26.0f, yPos + GetRandom(20) - 10.0f, ROCKETSMOKE);
            }

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case TORPEDO: {
            PartikelSystem.PushPartikel(xPos + 8.0f, yPos - 20.0f, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 20; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(33), yPos + GetRandom(10), BUBBLE);

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case EVILSHOT:
        case EVILSHOT2: {
            PartikelSystem.PushPartikel(xPos, yPos - 20.0f, EXPLOSION_MEDIUM2);

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case FLUGLASER: {
            for (int i = 0; i < 12; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(4), yPos + 10.0f + GetRandom(14), FUNKE);

            for (int i = 0; i < 6; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(4), yPos + 10.0f + GetRandom(14), LASERFUNKE2);

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::SPREADHIT);
        } break;

        case EISZAPFENSHOT: {
            PartikelSystem.PushPartikel(xPos - 10.0f, yPos + 8.0f, SNOWFLUSH);

            SoundManager.PlayWave(25, 128, 8000 + SDL_rand(4000), SOUND::SPREADHIT);
        } break;

        case EVILBLITZ: {
            Projectiles.PushProjectile(xPos - 290.0f, yPos - 300.0f, EVILBLITZ2);
            Projectiles.PushProjectile(xPos - 100.0f, yPos - 200.0f, EVILBLITZ2);
            Projectiles.PushProjectile(xPos + 100.0f, yPos - 100.0f, EVILBLITZ2);
            Projectiles.PushProjectile(xPos + 290.0f, yPos, EVILBLITZ2);

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case BLITZBEAM: {
            // Effect similar to a weak grenade (Damage = 0 - 100)
            //
            Gegner.DamageEnemiesonScreen(xPos, yPos, Damage);

            // Particulate matter
            //
            for (int i = 0; i < 300; i++)
                PartikelSystem.PushPartikel(xPos + Damage / 2.0f, yPos + Damage / 2.0f, BEAMSMOKE3);
            for (int i = 0; i < 100; i++)
                PartikelSystem.PushPartikel(xPos + Damage / 2.0f - 12, yPos + Damage / 2.0f - 12, BEAMSMOKE4);

            // 2 pressure waves (xPos shifted by 1 pixel, this propagates one with 30, the other with 10 pixels)
            //

            PartikelSystem.PushPartikel(xPos - 32.0f + (Damage / 2),
                                        yPos - 32.0f + (Damage / 2), BEAMSMOKE5);
            PartikelSystem.PushPartikel(xPos - 31.0f + (Damage / 2),
                                        yPos - 32.0f + (Damage / 2), BEAMSMOKE5);

            // Screen flashing
            int alpha = static_cast<int>(Damage * 2.0f);

            if (alpha > 255)
                alpha = 255;

            PartikelSystem.SetThunderColor(96, 128, 255, alpha);

            Damage = 0;

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::BLITZENDE);
            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

        } break;

            /*
                    case UFOLASER:
                    {
                        for (int i=0; i < 50; i++)
                            PartikelSystem.PushPartikel(xPos + rand()%42,      yPos + rand()%100 , LASERFUNKE);

                        for (i=0; i < 20; i++)
                            PartikelSystem.PushPartikel(xPos - 10 + rand()%42, yPos + 50 + rand()%20 , BLUE_EXPLOSION);

                        SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
                    } break;
            */

        case STELZLASER: {
            for (int i = 0; i < 50; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(60) - 6.0f, yPos + GetRandom(35) + 5.0f, PHARAOSMOKE);

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::SPREADHIT);
        } break;

        case PFLANZESHOT: {
            for (int i = 0; i < 20; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(16), yPos + GetRandom(16), FUNKE);

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::SPREADHIT);
        } break;

        case BRATKLOPSSHOT: {
            for (int i = 0; i < 5; i++)
                PartikelSystem.PushPartikel(xPos - 20.0f + GetRandom(40), yPos - 20.0f + GetRandom(40), EXPLOSION_GREEN);

            for (int i = 0; i < 100; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f + GetRandom(40), yPos + 10.0f + GetRandom(40), FUNKE2);

            SoundManager.PlayWave(100, 128, 10000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case DRONEBULLET: {
            SoundManager.PlayWave(50, 128, SDL_rand(2000) + 11025, SOUND::SPREADHIT);
            for (int i = 0; i < 12; i++)
                PartikelSystem.PushPartikel(xPos + 2.0f, yPos + 2.0f, FUNKE);

            PartikelSystem.PushPartikel(xPos, yPos, SMOKE3);

            if (GetRandom(3) == 0)
                for (int i = 0; i < 3; i++)
                    if (GetRandom(2) == 0)
                        PartikelSystem.PushPartikel(xPos + 2.0f, yPos - 12.0f, LONGFUNKE);
        } break;

        case SCHLEIMSHOT: {
            SoundManager.PlayWave(50, 128, SDL_rand(2000) + 11025, SOUND::MADE);
            PartikelSystem.PushPartikel(xPos, yPos, MADEBLUT);
        } break;

        case SKELETORGRANATE: {
            SoundManager.PlayWave(50, 128, SDL_rand(4000) + 8000, SOUND::EXPLOSION3);

            PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 20.0f, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 2; i++)
                PartikelSystem.PushPartikel(xPos - 10.0f + GetRandom(5), yPos - 10.0f, SPIDERSPLITTER);

            for (int i = 0; i < 15; i++)
                Projectiles.PushProjectile(xPos - 20.0f, yPos + i * 9.0f, FEUERFALLE);
        } break;

        case BLUEBOMB: {
            SoundManager.PlayWave(50, 128, SDL_rand(4000) + 8000, SOUND::EXPLOSION3);

            for (int i = 0; i < 10; i++)
                PartikelSystem.PushPartikel(xPos - 10.0f + GetRandom(20), yPos - 10.0f + GetRandom(20), BLUE_EXPLOSION);

            for (int i = 0; i < 15; i++)
                PartikelSystem.PushPartikel(xPos - 10.0f + GetRandom(20), yPos - 10.0f + GetRandom(20), WATERFLUSH_HIGH2);

        } break;

        case LAFASSSHOT: {
            SoundManager.PlayWave(100, 128, SDL_rand(2000) + 11025, SOUND::EXPLOSION3);
            PartikelSystem.PushPartikel(xPos, yPos, EXPLOSION_TRACE);

            for (int i = 0; i < 20; i++)
                PartikelSystem.PushPartikel(xPos + 10.0f + GetRandom(40), yPos + 10.0f + GetRandom(60), SPIDERSPLITTER);

            for (int i = 0; i < 5; i++)
                PartikelSystem.PushPartikel(xPos - 30.0f + GetRandom(66), yPos - 30.0f + GetRandom(83), EXPLOSION_MEDIUM2);
        } break;

        case ARCSHOT: {
            // PartikelSystem.PushPartikel(xPos + 8, yPos + 8, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 50; i++) {
                PartikelSystem.PushPartikel(xPos + GetRandom(20) - 10.0f, yPos + GetRandom(20) - 10.0f, ROCKETSMOKEBLUE);
                PartikelSystem.PushPartikel(xPos + GetRandom(20) - 10.0f, yPos + GetRandom(20) - 10.0f, ROCKETSMOKEBLUE);
            }

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case SNOWBOMB: {
            for (int i = 0; i < 8; i++)
                Projectiles.PushProjectile(xPos + GetRandom(60), yPos + GetRandom(50), SNOWBOMBSMALL);

            for (int i = 0; i < 20; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(70) - 10.0f, yPos + GetRandom(70) - 10.0f, SNOWFLUSH);

            SoundManager.PlayWave(100, 128, 6000 + SDL_rand(2000), SOUND::LANDEN);
        } break;

        case SNOWBOMBSMALL: {
            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos - 25.0f + GetRandom(20), yPos - 25.0f + GetRandom(20), SNOWFLUSH);

            SoundManager.PlayWave(100, 128, 6000 + SDL_rand(2000), SOUND::LANDEN);
        } break;

        case FETTESPINNESHOT:
        case FETTESPINNESHOT2: {
            SoundManager.PlayWave(100, 128, 16000, SOUND::SPREADHIT);
            SoundManager.PlayWave(100, 128, 8000, SOUND::SPREADHIT);

            for (int i = 0; i < 100; i++)
                PartikelSystem.PushPartikel(xPos - 5.0f + GetRandom(40), yPos - 5.0f + GetRandom(50), SMOKE2);

            for (int i = 0; i < 30; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(40), yPos + GetRandom(50), FUNKE);

            for (int i = 0; i < 40; i++)
                PartikelSystem.PushPartikel(xPos + GetRandom(20) + 10.0f, yPos + GetRandom(30) + 10.0f, PHARAOSMOKE);

        } break;

        case EIERBOMBE: {
            SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);

            for (int i = 0; i < 30; i++)
                PartikelSystem.PushPartikel(xPos - 20.0f + GetRandom(60), yPos - 20.0f + GetRandom(60), SMOKE3);

            PartikelSystem.PushPartikel(xPos - 40.0f, yPos - 40.0f, EXPLOSION_GIANT);

            for (int i = 0; i < 4; i++)
                PartikelSystem.PushPartikel(xPos - 30.0f + GetRandom(40), yPos - 30.0f + GetRandom(40), EXPLOSION_MEDIUM2);

        } break;

        case EVILROUND1: {
            for (int i = 0; i < 50; i++) {
                PartikelSystem.PushPartikel(xPos + GetRandom(20) - 10.0f, yPos + GetRandom(20) - 10.0f, EVILROUNDSMOKE);
            }

            SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        } break;

        case BOMBE:
        case BOMBEBIG: {
            float xdiff, ydiff, Abstand;

            // Check if the bomb hit a destructible wall
            //
            TileEngine.ExplodeWalls(static_cast<int>(xPos) / 20, static_cast<int>(yPos) / 20);

            // Explosive
            SoundManager.PlayWave(80, 128, 11025, SOUND::EXPLOSION1);
            SoundManager.PlayWave(50, 128, 8000 + SDL_rand(2000), SOUND::EXPLOSION3);

            int g = 2;

            if (ShotArt == BOMBEBIG)
                g = 5;

            for (int i = 0; i < g; i++) {
                PartikelSystem.PushPartikel(xPos - 26.0f, yPos - 26.0f, SMOKEBIG);
                PartikelSystem.PushPartikel(xPos + GetRandom(4), yPos + GetRandom(4), SPIDERSPLITTER);
            }

            PartikelSystem.PushPartikel(xPos - 24.0f, yPos - 24.0f, EXPLOSION_MEDIUM2);

            if (ShotArt == BOMBEBIG)
                PartikelSystem.PushPartikel(xPos - 55.0f, yPos - 55.0f, EXPLOSION_GIANT);

            // Check if an enemy was nearby and then depending on distance
            // Pulling off energy depending on bomb type more damage
            int schaden = 80;

            if (ShotArt == BOMBEBIG)
                schaden = 250;

            for (auto& pEnemy: Gegner.enemies)   // Not all through yet?
            {
                xdiff = (xPos + ShotRect[ShotArt].left + (ShotRect[ShotArt].right - ShotRect[ShotArt].left) / 2) -
                        (pEnemy->xPos + GegnerRect[pEnemy->GegnerArt].right / 2);
                ydiff = (yPos + ShotRect[ShotArt].top + (ShotRect[ShotArt].bottom - ShotRect[ShotArt].top) / 2) -
                        (pEnemy->yPos + GegnerRect[pEnemy->GegnerArt].bottom / 2);

                // DKS - Converted to float:
                Abstand = sqrtf((xdiff * xdiff) + (ydiff * ydiff));

                if (pEnemy->Active &&               // Is the enemy active at all?
                    pEnemy->Destroyable &&          // And destructible?
                    Abstand <= schaden &&           // And the distance is small enough?
                    pEnemy->GegnerArt != EXTRAS &&  // And not an extra?
                    pEnemy->GegnerArt != ONEUP &&   // And no one-up?
                    pEnemy->GegnerArt != DIAMANT)   // And not a diamond?
                {
                    // Blinking if not yet blinking
                    if (pEnemy->DamageTaken <= 0.0f)
                        pEnemy->RegisterHit(DamagePlayer ? nullptr : pParent);

                    pEnemy->Energy -= (schaden - Abstand) * 1.5f;  // Then pull off Energy depending on the distance
                }
            }

            // Check if the player was nearby, and if so, catapult it upwards
            for (int p = 0; p < NUMPLAYERS; p++) {
                xdiff = (xPos + ShotRect[ShotArt].left + (ShotRect[ShotArt].right - ShotRect[ShotArt].left) / 2) -
                        (Player[p].xpos + Player[p].CollideRect.right / 2);
                ydiff = (yPos + ShotRect[ShotArt].top + (ShotRect[ShotArt].bottom - ShotRect[ShotArt].top) / 2) -
                        (Player[p].ypos + Player[p].CollideRect.bottom / 2);

                // DKS - Converted to float:
                Abstand = sqrtf((xdiff * xdiff) + (ydiff * ydiff));

                if (((ShotArt == BOMBE && Abstand <= 60) ||
                        (ShotArt == BOMBEBIG && Abstand <= 80)) &&
                        (Player[p].Handlung == PlayerActionEnum::RADELN ||
                        Player[p].Handlung == PlayerActionEnum::RADELN_FALL)) {
                    if (ShotArt == BOMBE)
                        Player[p].yspeed -= 45.0f;  // Bombing
                    else
                        Player[p].yspeed -= 75.0f;  // Super bomb

                    Player[p].JumpAdd = PLAYER_JUMPADDSPEED;  // Leave
                    Player[p].Handlung = PlayerActionEnum::RADELN_FALL;         // As a wheel
                }
            }

        } break;

        case FLAMME:  // Flame splitter
        {
            SoundManager.PlayWave(25, 128, 11025, SOUND::EXPLOSION1);
            PartikelSystem.PushPartikel(xPos - 16, yPos - 16, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 8; i++)
                PartikelSystem.PushPartikel(xPos + 4.0f, yPos + 4.0f, FUNKE);

        } break;

        case KRABBLERLASER1: {
            SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::SPREADHIT);

            for (int i = 0; i < 24; i++)
                PartikelSystem.PushPartikel(xPos - 1.0f + GetRandom(2), yPos + static_cast<float>(i * 2) + GetRandom(2), LASERFUNKE2);
        } break;

        case KRABBLERLASER2: {
            SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::SPREADHIT);

            for (int i = 0; i < 8; i++)
                PartikelSystem.PushPartikel(xPos + 36.0f, yPos, LASERFUNKE2);
        } break;

        case KRABBLERLASER3: {
            SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::SPREADHIT);

            for (int i = 0; i < 8; i++)
                PartikelSystem.PushPartikel(xPos, yPos, LASERFUNKE2);
        } break;

        case GRENADE: {
            SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::EXPLOSION1);

            PartikelSystem.PushPartikel(xPos - 100.0f, yPos - 100.0f, EXPLOSION_GIGA);

            PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 20.0f, EXPLOSION_MEDIUM2);

            for (int i = 0; i < 100; i++) {
                PartikelSystem.PushPartikel(xPos - 20.0f + GetRandom(40), yPos - 20.0f + GetRandom(40), ROCKETSMOKE);

                PartikelSystem.PushPartikel(xPos - 20.0f + GetRandom(40), yPos - 20.0f + GetRandom(40), FUNKE);
            }

            for (int i = 0; i < 50; i++)
                PartikelSystem.PushPartikel(xPos - 20.0f + GetRandom(40), yPos - 20.0f + GetRandom(40), LONGFUNKE);

            PartikelSystem.PushPartikel(xPos - 128.0f, yPos - 128.0f, GRENADEFLARE);

            ShakeScreen(5, xPos, yPos, true);
            Gegner.DamageEnemiesonScreen(xPos, yPos, 400);
            TileEngine.ExplodeWalls(static_cast<int>(xPos) / 20, static_cast<int>(yPos) / 20);


        } break;

        case SHIELDSPAWNER: {
            SoundManager.PlayWave(75, 128, 15000 + SDL_rand(2000), SOUND::EXPLOSION1);

            for (int i = 0; i < 10; i++)
                PartikelSystem.PushPartikel(xPos - 5.0f + GetRandom(10), yPos - 5.0f + GetRandom(10), SMOKE);
            for (int i = 0; i < 30; i++)
                PartikelSystem.PushPartikel(xPos - 5.0f + GetRandom(10), yPos - 5.0f + GetRandom(10), FUNKE);
        } break;

        default:
            break;
    }

    Damage = 0;
}

// --------------------------------------------------------------------------------------
// ProjectileListClass functions
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Constructor : loading the projectile graphics
// --------------------------------------------------------------------------------------
ProjectileListClass::ProjectileListClass() {
}

void ProjectileListClass::LoadSprites() {
    // DKS - All of these 5 sprites are no longer globals, I moved them here cleaning up big messes
    //      and fixing ambiguous orders of calls to destructors.
    // Loading graphics for the lighting of various shots
    LaserSmoke.LoadImage("lasersmoke.png", 128, 128, 128, 128, 1, 1);
    LaserSmokeBig.LoadImage("lasersmoke_big.png", 256, 256, 256, 256, 1, 1);
    SpreadShotSmoke.LoadImage("spreadshotsmoke.png", 64, 64, 64, 64, 1, 1);
    PowerlineSmoke.LoadImage("powerlinesmoke.png", 160, 20, 80, 20, 2, 1);
    LavaFlare.LoadImage("lavaflare.png", 120, 120, 120, 120, 1, 1);

    // DKS - Moved these three here from being globals in Player.cpp (same reasoning as above note)
    Blitzstrahl[0].LoadImage("blitzstrahl1.png", 32, 32, 32, 32, 1, 1);
    Blitzstrahl[1].LoadImage("blitzstrahl2.png", 32, 32, 32, 32, 1, 1);
    Blitzstrahl[2].LoadImage("blitzstrahl3.png", 32, 32, 32, 32, 1, 1);
    Blitzstrahl[3].LoadImage("blitzstrahl4.png", 32, 32, 32, 32, 1, 1);
    Blitzflash[0].LoadImage("blitzflash1.png", 66, 64, 66, 64, 1, 1);
    Blitzflash[1].LoadImage("blitzflash2.png", 66, 64, 66, 64, 1, 1);
    Blitzflash[2].LoadImage("blitzflash3.png", 66, 64, 66, 64, 1, 1);
    Blitzflash[3].LoadImage("blitzflash4.png", 66, 64, 66, 64, 1, 1);
    BlitzTexture.LoadImage("blitztexture.png", 64, 64, 64, 64, 1, 1);
    // Loading players graphics
    SchussFlamme[0].LoadImage("schussflamme.png", 76, 72, 38, 24, 2, 3);
    SchussFlamme[1].LoadImage("schussflamme2.png", 80, 108, 40, 36, 2, 3);
    SchussFlamme[2].LoadImage("schussflamme3.png", 48, 114, 24, 38, 2, 3);
    SchussFlammeFlare.LoadImage("schussflammeflare.png", 140, 140, 140, 140, 1, 1);

    // Diamond shot
    ProjectileGrafix[DIAMONDSHOT].LoadImage("diamant.png", 261, 29, 29, 29, 9, 1);
    ShotRect[DIAMONDSHOT].left = 5;
    ShotRect[DIAMONDSHOT].right = 24;
    ShotRect[DIAMONDSHOT].top = 5;
    ShotRect[DIAMONDSHOT].bottom = 24;

    // Skeletor projectile
    ProjectileGrafix[SKELETOR_SHOT].LoadImage("skeletor_shot.png", 5, 40, 5, 40, 1, 1);
    ShotRect[SKELETOR_SHOT].left = 10;
    ShotRect[SKELETOR_SHOT].right = 30;
    ShotRect[SKELETOR_SHOT].top = 10;
    ShotRect[SKELETOR_SHOT].bottom = 30;

    // Spreadshot
    ProjectileGrafix[SPREADSHOT].LoadImage("spreadshot.png", 16, 16, 16, 16, 1, 1);
    ShotRect[SPREADSHOT].left = 4;
    ShotRect[SPREADSHOT].right = 12;
    ShotRect[SPREADSHOT].top = 4;
    ShotRect[SPREADSHOT].bottom = 12;

    // Spreadshot2
    ProjectileGrafix[SPREADSHOT2].LoadImage("spreadshot2.png", 20, 20, 20, 20, 1, 1);
    ShotRect[SPREADSHOT2].left = 2;
    ShotRect[SPREADSHOT2].right = 16;
    ShotRect[SPREADSHOT2].top = 2;
    ShotRect[SPREADSHOT2].bottom = 16;

    // Riesen Spreadshot
    ProjectileGrafix[SPREADSHOTBIG].LoadImage("spreadshot_big.png", 32, 32, 32, 32, 1, 1);
    ShotRect[SPREADSHOTBIG].left = 4;
    ShotRect[SPREADSHOTBIG].right = 28;
    ShotRect[SPREADSHOTBIG].top = 4;
    ShotRect[SPREADSHOTBIG].bottom = 28;

    // Giant spreadshot double
    ProjectileGrafix[SPREADSHOTBIG2].LoadImage("spreadshot_big2.png", 40, 40, 40, 40, 1, 1);
    ShotRect[SPREADSHOTBIG2].left = 6;
    ShotRect[SPREADSHOTBIG2].right = 34;
    ShotRect[SPREADSHOTBIG2].top = 6;
    ShotRect[SPREADSHOTBIG2].bottom = 34;

    // Bounceshot
    ProjectileGrafix[BOUNCESHOT1].LoadImage("bounce1.png", 24, 24, 24, 24, 1, 1);
    ShotRect[BOUNCESHOT1].left = 4;
    ShotRect[BOUNCESHOT1].right = 20;
    ShotRect[BOUNCESHOT1].top = 4;
    ShotRect[BOUNCESHOT1].bottom = 20;

    ProjectileGrafix[BOUNCESHOT2].LoadImage("bounce2.png", 16, 16, 16, 16, 1, 1);
    ShotRect[BOUNCESHOT2].left = 4;
    ShotRect[BOUNCESHOT2].right = 12;
    ShotRect[BOUNCESHOT2].top = 4;
    ShotRect[BOUNCESHOT2].bottom = 12;

    ProjectileGrafix[BOUNCESHOT3].LoadImage("bounce3.png", 10, 10, 10, 10, 1, 1);
    ShotRect[BOUNCESHOT3].left = 0;
    ShotRect[BOUNCESHOT3].right = 10;
    ShotRect[BOUNCESHOT3].top = 0;
    ShotRect[BOUNCESHOT3].bottom = 10;

    // Riesen Bounceshot
    ProjectileGrafix[BOUNCESHOTBIG1].LoadImage("bounce_big1.png", 48, 48, 48, 48, 1, 1);
    ShotRect[BOUNCESHOTBIG1].left = 8;
    ShotRect[BOUNCESHOTBIG1].right = 40;
    ShotRect[BOUNCESHOTBIG1].top = 8;
    ShotRect[BOUNCESHOTBIG1].bottom = 40;

    ProjectileGrafix[BOUNCESHOTBIG2].LoadImage("bounce_big2.png", 32, 32, 32, 32, 1, 1);
    ShotRect[BOUNCESHOTBIG2].left = 4;
    ShotRect[BOUNCESHOTBIG2].right = 28;
    ShotRect[BOUNCESHOTBIG2].top = 4;
    ShotRect[BOUNCESHOTBIG2].bottom = 28;

    ProjectileGrafix[BOUNCESHOTBIG3].LoadImage("bounce_big3.png", 20, 20, 20, 20, 1, 1);
    ShotRect[BOUNCESHOTBIG3].left = 2;
    ShotRect[BOUNCESHOTBIG3].right = 18;
    ShotRect[BOUNCESHOTBIG3].top = 2;
    ShotRect[BOUNCESHOTBIG3].bottom = 18;

    // Lasershot
    ProjectileGrafix[LASERSHOT].LoadImage("laser.png", 9, 48, 9, 48, 1, 1);
    ShotRect[LASERSHOT].left = -4;
    ShotRect[LASERSHOT].right = 15;
    ShotRect[LASERSHOT].top = 18;
    ShotRect[LASERSHOT].bottom = 30;

    // Lasershot2
    ProjectileGrafix[LASERSHOT2].LoadImage("laser2.png", 160, 48, 16, 48, 10, 1);
    ShotRect[LASERSHOT2].left = 0;
    ShotRect[LASERSHOT2].right = 20;
    ShotRect[LASERSHOT2].top = 12;
    ShotRect[LASERSHOT2].bottom = 38;

    // Giant Laser Shot
    ProjectileGrafix[LASERSHOTBIG].LoadImage("laserbig.png", 16, 80, 16, 80, 1, 1);
    ShotRect[LASERSHOTBIG].left = 0;
    ShotRect[LASERSHOTBIG].right = 30;
    ShotRect[LASERSHOTBIG].top = 30;
    ShotRect[LASERSHOTBIG].bottom = 50;

    // Giant Laser Shot
    ProjectileGrafix[LASERSHOTBIG2].LoadImage("laserbig2.png", 280, 80, 28, 80, 10, 1);
    ShotRect[LASERSHOTBIG2].left = 0;
    ShotRect[LASERSHOTBIG2].right = 30;
    ShotRect[LASERSHOTBIG2].top = 30;
    ShotRect[LASERSHOTBIG2].bottom = 50;

    // Walker Laser
    ProjectileGrafix[WALKER_LASER].LoadImage("walker-laser.png", 32, 3, 32, 3, 1, 1);
    ShotRect[WALKER_LASER].left = 0;
    ShotRect[WALKER_LASER].right = 32;
    ShotRect[WALKER_LASER].top = 0;
    ShotRect[WALKER_LASER].bottom = 3;

    // Gun turret ball
    ProjectileGrafix[CANONBALL].LoadImage("canonball.png", 8, 8, 8, 8, 1, 1);
    ShotRect[CANONBALL].left = 0;
    ShotRect[CANONBALL].right = 8;
    ShotRect[CANONBALL].top = 0;
    ShotRect[CANONBALL].bottom = 8;

    // Powerline
    ProjectileGrafix[POWERLINE].LoadImage("powerline.png", 80, 20, 40, 20, 2, 1);
    ShotRect[POWERLINE].left = 0;
    ShotRect[POWERLINE].right = 20;
    ShotRect[POWERLINE].top = 0;
    ShotRect[POWERLINE].bottom = 20;

    // Ball ceiling tower
    ProjectileGrafix[SUCHSCHUSS].LoadImage("suchschuss.png", 8, 8, 8, 8, 1, 1);
    ShotRect[SUCHSCHUSS].left = 0;
    ShotRect[SUCHSCHUSS].right = 8;
    ShotRect[SUCHSCHUSS].top = 0;
    ShotRect[SUCHSCHUSS].bottom = 8;

    // Blue projectile of the Giant Wasps
    ProjectileGrafix[SUCHSCHUSS2].LoadImage("suchschuss2.png", 64, 16, 16, 16, 4, 1);
    ShotRect[SUCHSCHUSS2].left = 1;
    ShotRect[SUCHSCHUSS2].right = 15;
    ShotRect[SUCHSCHUSS2].top = 1;
    ShotRect[SUCHSCHUSS2].bottom = 15;

    // Green golem shot
    ProjectileGrafix[GOLEMSCHUSS].LoadImage("golemschuss.png", 100, 100, 20, 20, 5, 5);
    ShotRect[GOLEMSCHUSS].left = 2;
    ShotRect[GOLEMSCHUSS].right = 18;
    ShotRect[GOLEMSCHUSS].top = 2;
    ShotRect[GOLEMSCHUSS].bottom = 18;

    // Green skeletor projectile
    ProjectileGrafix[TURRIEXTRAWURST].LoadImage("golemschuss.png", 100, 100, 20, 20, 5, 5);
    ShotRect[TURRIEXTRAWURST].left = 2;
    ShotRect[TURRIEXTRAWURST].right = 18;
    ShotRect[TURRIEXTRAWURST].top = 2;
    ShotRect[TURRIEXTRAWURST].bottom = 18;

    // Lilaner slow spider shot
    ProjectileGrafix[SPIDERSLOW].LoadImage("spiderslow.png", 200, 200, 40, 40, 5, 5);
    ShotRect[SPIDERSLOW].left = 5;
    ShotRect[SPIDERSLOW].right = 35;
    ShotRect[SPIDERSLOW].top = 5;
    ShotRect[SPIDERSLOW].bottom = 35;

    // Lilan spider lasers
    ProjectileGrafix[SPIDERLASER].LoadImage("fetterspinnenlaser.png", 64, 128, 64, 128, 1, 1);
    ShotRect[SPIDERLASER].left = 0;
    ShotRect[SPIDERLASER].right = 500;
    ShotRect[SPIDERLASER].top = 0;
    ShotRect[SPIDERLASER].bottom = 10;

    // Spider projectile
    ProjectileGrafix[SPIDERSHOT].LoadImage("spidershot.png", 96, 48, 96, 48, 1, 1);
    ShotRect[SPIDERSHOT].left = 24;
    ShotRect[SPIDERSHOT].right = 72;
    ShotRect[SPIDERSHOT].top = 12;
    ShotRect[SPIDERSHOT].bottom = 36;

    // Spider-weft 2
    ProjectileGrafix[SPIDERSHOT2].LoadImage("spidershot2.png", 48, 48, 48, 48, 1, 1);
    ShotRect[SPIDERSHOT2].left = 16;
    ShotRect[SPIDERSHOT2].right = 32;
    ShotRect[SPIDERSHOT2].top = 16;
    ShotRect[SPIDERSHOT2].bottom = 32;

    // Player Wheel Bomb
    ProjectileGrafix[BOMBE].LoadImage("bombe_small.png", 128, 32, 16, 16, 8, 2);
    ShotRect[BOMBE].left = 0;
    ShotRect[BOMBE].right = 16;
    ShotRect[BOMBE].top = 0;
    ShotRect[BOMBE].bottom = 12;

    // Player Wheel Bomb
    ProjectileGrafix[BOMBEBIG].LoadImage("bombe_big.png", 192, 48, 24, 24, 8, 2);
    ShotRect[BOMBEBIG].left = 0;
    ShotRect[BOMBEBIG].right = 24;
    ShotRect[BOMBEBIG].top = 0;
    ShotRect[BOMBEBIG].bottom = 20;

    // Flame splitter
    ProjectileGrafix[FLAMME].LoadImage("flamme.png", 192, 96, 48, 48, 4, 2);
    ShotRect[FLAMME].left = 16;
    ShotRect[FLAMME].right = 32;
    ShotRect[FLAMME].top = 16;
    ShotRect[FLAMME].bottom = 32;

    // Flame of the wall flamethrower
    ProjectileGrafix[FEUERFALLE].LoadImage("flame.png", 504, 500, 84, 100, 6, 5);
    ShotRect[FEUERFALLE].left = 30;
    ShotRect[FEUERFALLE].right = 54;
    ShotRect[FEUERFALLE].top = 30;
    ShotRect[FEUERFALLE].bottom = 70;

    // Mini-dragon fireball
    ProjectileGrafix[FIREBALL].LoadImage("fireball.png", 24, 48, 24, 48, 1, 1);
    ShotRect[FIREBALL].left = 0;
    ShotRect[FIREBALL].right = 24;
    ShotRect[FIREBALL].top = 12;
    ShotRect[FIREBALL].bottom = 36;

    // Giant dragon fireball
    ProjectileGrafix[FIREBALL_BIG].LoadImage("fireball_big.png", 60, 54, 60, 54, 1, 1);
    ShotRect[FIREBALL_BIG].left = 8;
    ShotRect[FIREBALL_BIG].right = 52;
    ShotRect[FIREBALL_BIG].top = 8;
    ShotRect[FIREBALL_BIG].bottom = 46;

    // Giant dragon fireball
    ProjectileGrafix[FIREBALL_BOMB].LoadImage("fireball_big.png", 60, 54, 60, 54, 1, 1);
    ShotRect[FIREBALL_BOMB].left = 8;
    ShotRect[FIREBALL_BOMB].right = 52;
    ShotRect[FIREBALL_BOMB].top = 8;
    ShotRect[FIREBALL_BOMB].bottom = 46;

    // Glanders shot of glanders pot
    ProjectileGrafix[ROTZSHOT].LoadImage("rotzshot.png", 80, 80, 16, 16, 5, 5);
    ShotRect[ROTZSHOT].left = 2;
    ShotRect[ROTZSHOT].right = 14;
    ShotRect[ROTZSHOT].top = 2;
    ShotRect[ROTZSHOT].bottom = 14;

    // Flame of the wall flamethrower
    ProjectileGrafix[GOLEMSAEULE].LoadImage("flame.png", 504, 500, 84, 100, 6, 5);
    ShotRect[GOLEMSAEULE].left = 30;
    ShotRect[GOLEMSAEULE].right = 54;
    ShotRect[GOLEMSAEULE].top = 30;
    ShotRect[GOLEMSAEULE].bottom = 70;

    // Flame of the Lavaman
    ProjectileGrafix[FEUERFALLE_LAVAMANN].LoadImage("flame.png", 504, 500, 84, 100, 6, 5);
    ShotRect[FEUERFALLE_LAVAMANN].left = 30;
    ShotRect[FEUERFALLE_LAVAMANN].right = 54;
    ShotRect[FEUERFALLE_LAVAMANN].top = 30;
    ShotRect[FEUERFALLE_LAVAMANN].bottom = 70;

    // Flame of the fire spider
    ProjectileGrafix[PLAYERFIRE].LoadImage("flame.png", 504, 500, 84, 100, 6, 5);
    ShotRect[PLAYERFIRE].left = 30;
    ShotRect[PLAYERFIRE].right = 54;
    ShotRect[PLAYERFIRE].top = 30;
    ShotRect[PLAYERFIRE].bottom = 70;

    // Flame of the fire spider
    ProjectileGrafix[SPIDERFIRE].LoadImage("flame.png", 504, 500, 84, 100, 6, 5);
    ShotRect[SPIDERFIRE].left = 30;
    ShotRect[SPIDERFIRE].right = 54;
    ShotRect[SPIDERFIRE].top = 30;
    ShotRect[SPIDERFIRE].bottom = 70;

    // Ceiling crawler laser
    ProjectileGrafix[KRABBLERLASER1].LoadImage("krabblerlaser1.png", 4, 48, 4, 48, 1, 1);
    ShotRect[KRABBLERLASER1].left = 0;
    ShotRect[KRABBLERLASER1].right = 4;
    ShotRect[KRABBLERLASER1].top = 0;
    ShotRect[KRABBLERLASER1].bottom = 48;

    // Laser of the wall crawler left
    ProjectileGrafix[KRABBLERLASER2].LoadImage("krabblerlaser2.png", 48, 4, 48, 4, 1, 1);
    ShotRect[KRABBLERLASER2].left = 0;
    ShotRect[KRABBLERLASER2].right = 48;
    ShotRect[KRABBLERLASER2].top = 0;
    ShotRect[KRABBLERLASER2].bottom = 4;

    // Laser of the wall crawler right
    ProjectileGrafix[KRABBLERLASER3].LoadImage("krabblerlaser2.png", 48, 4, 48, 4, 1, 1);
    ShotRect[KRABBLERLASER3].left = 0;
    ShotRect[KRABBLERLASER3].right = 48;
    ShotRect[KRABBLERLASER3].top = 0;
    ShotRect[KRABBLERLASER3].bottom = 4;

    // Projectile of the Pharaoh's Head
    ProjectileGrafix[PHARAOLASER].LoadImage("pharaolaser.png", 96, 96, 48, 48, 2, 2);
    ShotRect[PHARAOLASER] = {12, 12, 36, 36};

    // Grenades
    ProjectileGrafix[GRENADE].LoadImage("grenade.png", 11, 14, 11, 14, 1, 1);
    ShotRect[GRENADE].left = 0;
    ShotRect[GRENADE].right = 11;
    ShotRect[GRENADE].top = 0;
    ShotRect[GRENADE].bottom = 14;

    // Rocket
    ProjectileGrafix[ROCKET].LoadImage("rocket.png", 225, 225, 75, 75, 3, 3);
    ShotRect[ROCKET].left = 20;
    ShotRect[ROCKET].right = 55;
    ShotRect[ROCKET].top = 20;
    ShotRect[ROCKET].bottom = 55;

    ProjectileGrafix[ROCKETSPIDER].LoadImage("rocket.png", 225, 225, 75, 75, 3, 3);
    ShotRect[ROCKETSPIDER].left = 20;
    ShotRect[ROCKETSPIDER].right = 55;
    ShotRect[ROCKETSPIDER].top = 20;
    ShotRect[ROCKETSPIDER].bottom = 55;

    // Rocket
    ProjectileGrafix[ROCKETWERFER].LoadImage("rocketwerfer.png", 45, 24, 45, 12, 1, 2);
    ShotRect[ROCKETWERFER].left = 0;
    ShotRect[ROCKETWERFER].right = 45;
    ShotRect[ROCKETWERFER].top = 0;
    ShotRect[ROCKETWERFER].bottom = 12;

    // Torpedo
    ProjectileGrafix[TORPEDO].LoadImage("torpedo.png", 33, 20, 33, 10, 1, 2);
    ShotRect[TORPEDO].left = 0;
    ShotRect[TORPEDO].right = 33;
    ShotRect[TORPEDO].top = 0;
    ShotRect[TORPEDO].bottom = 10;

    // EvilShot
    ProjectileGrafix[EVILSHOT].LoadImage("evilshot.png", 32, 16, 32, 16, 1, 1);
    ShotRect[EVILSHOT].left = 0;
    ShotRect[EVILSHOT].right = 32;
    ShotRect[EVILSHOT].top = 0;
    ShotRect[EVILSHOT].bottom = 16;

    // EvilShot2
    ProjectileGrafix[EVILSHOT2].LoadImage("evilshot2.png", 32, 16, 32, 16, 1, 1);
    ShotRect[EVILSHOT2].left = 0;
    ShotRect[EVILSHOT2].right = 32;
    ShotRect[EVILSHOT2].top = 0;
    ShotRect[EVILSHOT2].bottom = 16;

    // EvilBlitz
    ProjectileGrafix[EVILBLITZ].LoadImage("evilblitz.png", 140, 100, 70, 100, 2, 1);
    ShotRect[EVILBLITZ].left = 0;
    ShotRect[EVILBLITZ].right = 70;
    ShotRect[EVILBLITZ].top = 0;
    ShotRect[EVILBLITZ].bottom = 100;

    // BeamBlitz
    ProjectileGrafix[BLITZBEAM].LoadImage("blitzbeam.png", 320, 320, 160, 160, 2, 2);
    ShotRect[BLITZBEAM].left = 40;
    ShotRect[BLITZBEAM].right = 120;
    ShotRect[BLITZBEAM].top = 40;
    ShotRect[BLITZBEAM].bottom = 120;

    // Ufolasers
    ProjectileGrafix[UFOLASER].LoadImage("ufolaser.png", 340, 100, 34, 100, 10, 1);
    ShotRect[UFOLASER].left = 5;
    ShotRect[UFOLASER].right = 29;
    ShotRect[UFOLASER].top = 10;
    ShotRect[UFOLASER].bottom = 90;

    // Stelz lasers
    ProjectileGrafix[STELZLASER].LoadImage("stelzlaser.png", 120, 43, 60, 43, 2, 1);
    ShotRect[STELZLASER].left = 5;
    ShotRect[STELZLASER].right = 55;
    ShotRect[STELZLASER].top = 5;
    ShotRect[STELZLASER].bottom = 38;

    // Vegetable crop
    ProjectileGrafix[PFLANZESHOT].LoadImage("pflanzeschuss.png", 64, 16, 16, 16, 4, 1);
    ShotRect[PFLANZESHOT].left = 1;
    ShotRect[PFLANZESHOT].right = 15;
    ShotRect[PFLANZESHOT].top = 1;
    ShotRect[PFLANZESHOT].bottom = 15;

    // Bratklops projectile
    // DKS - There was only one frame in this image file, but four are specified here:
    //      I've changed it from 2,2 to 1,1. Also see my notes in Boss_Bratklops.cpp.
    //      I've also fixed the right and bottom coordinates of ShotRect:
    // ProjectileGrafix[BRATKLOPSSHOT].LoadImage("bratklopsshot.png", 60, 60, 60, 60, 2, 2);
    ProjectileGrafix[BRATKLOPSSHOT].LoadImage("bratklopsshot.png", 60, 60, 60, 60, 1, 1);
    ShotRect[BRATKLOPSSHOT].left = 10;
    ShotRect[BRATKLOPSSHOT].right = 50;
    ShotRect[BRATKLOPSSHOT].top = 10;
    ShotRect[BRATKLOPSSHOT].bottom = 50;

    // Dronebullet
    ProjectileGrafix[DRONEBULLET].LoadImage("dronebullet.png", 48, 12, 12, 12, 4, 1);
    ShotRect[DRONEBULLET].left = 2;
    ShotRect[DRONEBULLET].right = 10;
    ShotRect[DRONEBULLET].top = 2;
    ShotRect[DRONEBULLET].bottom = 10;

    // Mucus shot
    ProjectileGrafix[SCHLEIMSHOT].LoadImage("schleimshot.png", 12, 12, 12, 12, 1, 1);
    ShotRect[SCHLEIMSHOT].left = 2;
    ShotRect[SCHLEIMSHOT].right = 10;
    ShotRect[SCHLEIMSHOT].top = 2;
    ShotRect[SCHLEIMSHOT].bottom = 10;

    // LaFass
    ProjectileGrafix[LAFASSSHOT].LoadImage("lafass_fall.png", 264, 332, 66, 83, 4, 4);
    ShotRect[LAFASSSHOT].left = 10;
    ShotRect[LAFASSSHOT].right = 56;
    ShotRect[LAFASSSHOT].top = 10;
    ShotRect[LAFASSSHOT].bottom = 73;

    // EvilBlitz2
    ProjectileGrafix[EVILBLITZ2].LoadImage("evilblitz2.png", 140, 400, 70, 400, 2, 1);
    ShotRect[EVILBLITZ2].left = 0;
    ShotRect[EVILBLITZ2].right = 70;
    ShotRect[EVILBLITZ2].top = 0;
    ShotRect[EVILBLITZ2].bottom = 400;

    // Flight Lasers
    ProjectileGrafix[FLUGLASER].LoadImage("flugkanonelaser.png", 8, 32, 8, 32, 1, 1);
    ShotRect[FLUGLASER].left = 0;
    ShotRect[FLUGLASER].right = 8;
    ShotRect[FLUGLASER].top = 0;
    ShotRect[FLUGLASER].bottom = 32;

    // Ice-tip projectile
    ProjectileGrafix[EISZAPFENSHOT].LoadImage("eiszapfenshot.png", 12, 48, 12, 48, 1, 1);
    ShotRect[EISZAPFENSHOT].left = 2;
    ShotRect[EISZAPFENSHOT].right = 10;
    ShotRect[EISZAPFENSHOT].top = 0;
    ShotRect[EISZAPFENSHOT].bottom = 48;

    // Projectile flying in the bow
    ProjectileGrafix[ARCSHOT].LoadImage("arcshot.png", 8, 8, 8, 8, 1, 1);
    ShotRect[ARCSHOT].left = 0;
    ShotRect[ARCSHOT].right = 8;
    ShotRect[ARCSHOT].top = 0;
    ShotRect[ARCSHOT].bottom = 8;

    // Snow Bomb
    ProjectileGrafix[SNOWBOMB].LoadImage("snowbomb.png", 480, 320, 80, 80, 6, 4);
    ShotRect[SNOWBOMB].left = 10;
    ShotRect[SNOWBOMB].right = 70;
    ShotRect[SNOWBOMB].top = 10;
    ShotRect[SNOWBOMB].bottom = 70;

    // Snow Bomb Small
    ProjectileGrafix[SNOWBOMBSMALL].LoadImage("snowbombsmall.png", 120, 80, 20, 20, 6, 4);
    ShotRect[SNOWBOMBSMALL].left = 5;
    ShotRect[SNOWBOMBSMALL].right = 15;
    ShotRect[SNOWBOMBSMALL].top = 5;
    ShotRect[SNOWBOMBSMALL].bottom = 15;

    // large spider projectile
    ProjectileGrafix[FETTESPINNESHOT].LoadImage("fettespinneshot.png", 160, 50, 40, 50, 4, 1);
    ShotRect[FETTESPINNESHOT].left = 5;
    ShotRect[FETTESPINNESHOT].right = 35;
    ShotRect[FETTESPINNESHOT].top = 5;
    ShotRect[FETTESPINNESHOT].bottom = 45;

    // large spider projectile
    ProjectileGrafix[FETTESPINNESHOT2].LoadImage("fettespinneshot2.png", 160, 50, 40, 50, 4, 1);
    ShotRect[FETTESPINNESHOT2].left = 5;
    ShotRect[FETTESPINNESHOT2].right = 35;
    ShotRect[FETTESPINNESHOT2].top = 5;
    ShotRect[FETTESPINNESHOT2].bottom = 45;

    // Egg Man's Egg Bomb
    ProjectileGrafix[EIERBOMBE].LoadImage("eierbombe.png", 125, 100, 25, 25, 5, 4);
    ShotRect[EIERBOMBE].left = 5;
    ShotRect[EIERBOMBE].right = 20;
    ShotRect[EIERBOMBE].top = 5;
    ShotRect[EIERBOMBE].bottom = 20;

    // The All-Round Shoot of the Evil Hurrican
    ProjectileGrafix[EVILROUND1].LoadImage("evilround.png", 10, 10, 10, 10, 1, 1);
    ShotRect[EVILROUND1].left = 0;
    ShotRect[EVILROUND1].right = 10;
    ShotRect[EVILROUND1].top = 0;
    ShotRect[EVILROUND1].bottom = 10;

    // Loading SmartBomb
    ProjectileGrafix[SMARTBOMB].LoadImage("druckwelle.png", 256, 256, 256, 256, 1, 1);
    ShotRect[SMARTBOMB].left = 0;
    ShotRect[SMARTBOMB].right = 256;
    ShotRect[SMARTBOMB].top = 0;
    ShotRect[SMARTBOMB].bottom = 256;

    // Protective shield generator
    ProjectileGrafix[SHIELDSPAWNER].LoadImage("shieldspawner.png", 120, 12, 12, 12, 10, 1);
    ShotRect[SHIELDSPAWNER].left = 0;
    ShotRect[SHIELDSPAWNER].right = 12;
    ShotRect[SHIELDSPAWNER].top = 0;
    ShotRect[SHIELDSPAWNER].bottom = 12;

    // Loading the Blue Bomb
    ProjectileGrafix[BLUEBOMB].LoadImage("blauebombe.png", 150, 120, 30, 30, 5, 4);
    ShotRect[BLUEBOMB].left = 4;
    ShotRect[BLUEBOMB].right = 26;
    ShotRect[BLUEBOMB].top = 4;
    ShotRect[BLUEBOMB].bottom = 26;

    // Loading the Blue Bomb
    ProjectileGrafix[SKELETORGRANATE].LoadImage("skeletor_granate.png", 100, 60, 20, 30, 5, 2);
    ShotRect[SKELETORGRANATE].left = 4;
    ShotRect[SKELETORGRANATE].right = 16;
    ShotRect[SKELETORGRANATE].top = 4;
    ShotRect[SKELETORGRANATE].bottom = 15;

    // Loading the Blue Bomb
    ProjectileGrafix[ELEKTROPAMPE].LoadImage("elektropampe.png", 640, 640, 640, 128, 1, 5);
    ShotRect[ELEKTROPAMPE].left = 0;
    ShotRect[ELEKTROPAMPE].right = 640;
    ShotRect[ELEKTROPAMPE].top = 0;
    ShotRect[ELEKTROPAMPE].bottom = 128;

    // Loading the Blue Bomb
    ProjectileGrafix[ELEKTROSCHUSS].LoadImage("spidershot2.png", 48, 48, 48, 48, 1, 1);
    ShotRect[ELEKTROSCHUSS].left = 16;
    ShotRect[ELEKTROSCHUSS].right = 32;
    ShotRect[ELEKTROSCHUSS].top = 16;
    ShotRect[ELEKTROSCHUSS].bottom = 32;
}

// --------------------------------------------------------------------------------------
// Destructor: Delete the entire list and release the projectile graphics
// --------------------------------------------------------------------------------------

ProjectileListClass::~ProjectileListClass() {
    ClearAll();
}

// --------------------------------------------------------------------------------------
// Add projectile "Art"
// --------------------------------------------------------------------------------------

// DKS - Modified to support new pooled memory manager as well as the fact that
//      projectile list is now singly-linked
#if 0
bool ProjectileListClass::PushProjectile(float x, float y, int Art, PlayerClass* pTemp)
{
    if(NumProjectiles >= MAX_SHOTS)					// Reached the limit?
        return false;

    ProjectileClass *pNew = new ProjectileClass;	// New projectile to be created

    pNew->CreateShot(x, y, Art, pTemp);					// Creating a new projectile

    if(pStart==nullptr)						// List empty?
    {
        pStart = pNew;						// Yes, then new projectile equals the first
        pEnd   = pNew;						// and the last projectile

        pStart->pNext=nullptr;					// There are no neighboring nodes
        pStart->pPrev=nullptr;					// when the list has a single projectile
    }
    else									// The list is not empty
    {
        pEnd->pNext = pNew;					// Last projectile points to the new
        pNew->pPrev = pEnd;					// Last projectile is no longer the last

        pNew->pNext = nullptr;					// After the new projectile, none will come
        pEnd		= pNew;					// Since it is now the last in the list
    }

    NumProjectiles++;							// Increase projectile number
    return true;
}
#endif  // 0

bool ProjectileListClass::PushProjectile(float x, float y, int Art, PlayerClass *pTemp) {
    if (GetNumProjectiles() >= MAX_SHOTS)
        return false;

#ifdef USE_NO_MEMPOOLING
    ProjectileClass *pNew = new ProjectileClass;
#else
    ProjectileClass *pNew = projectile_pool.alloc();
#endif

    pNew->CreateShot(x, y, Art, pTemp);

    projectiles.push_front(pNew);

    return true;
}

// --------------------------------------------------------------------------------------
// Adding BlitzBeam
// --------------------------------------------------------------------------------------

bool ProjectileListClass::PushBlitzBeam(int Size, float Richtung, PlayerClass *pSource) {
    if (GetNumProjectiles() >= MAX_SHOTS)  // Reached the limit?
        return false;

#ifdef USE_NO_MEMPOOLING
    ProjectileClass *pNew = new ProjectileClass;
#else
    ProjectileClass *pNew = projectile_pool.alloc();
#endif

    pNew->ShotArt = BLITZBEAM;
    pNew->xPos = pSource->xpos - Size / 2.0f + 20;
    pNew->yPos = pSource->ypos - Size / 2.0f + 32;
    pNew->xPosOld = pNew->xPos;
    pNew->yPosOld = pNew->yPos;
    pNew->AnimPhase = 0;
    pNew->AnimCount = 0.0f;
    // DKS - off-by-one error:
    // pNew->AnimEnde     = 4;
    pNew->AnimEnde = 3;
    pNew->AnimSpeed = 0.5f;
    pNew->Damage = Size;
    pNew->DamagePlayer = false;
    pNew->BounceWalls = false;
    pNew->pParent = pSource;
    pNew->ExplodeOnImpact = false;
    pNew->OwnDraw = true;

    Richtung += 180;
    clampAngle(Richtung);

    // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
    // Converted to wheel
    // Richtung = PI * Richtung / 180.0f;
    // pNew->xSpeed	= static_cast<float>(-40.0f * sin(Richtung));
    // pNew->ySpeed	= static_cast<float>( 40.0f * cos(Richtung));
    pNew->xSpeed = -40.0f * sin_deg(Richtung);
    pNew->ySpeed = 40.0f * cos_deg(Richtung);

    // DKS - Since our ProjectileClass constructor is now empty, and the BLITZBEAM projectile
    //      does not use CreateShot(), we must insert the missing four pieces of the old
    //      constructor here:
    pNew->xAcc = 0.0f;
    pNew->yAcc = 0.0f;
    pNew->Counter = 0.0f;
    pNew->Winkel = -10000.0f;  // is used by the fewest shots

    // DKS - Dividing an int by a float and then casting to an int again makes no sense at all:
    // ShotRect[BLITZBEAM].left   = static_cast<int>(Size / 4.0f),
    //                    ShotRect[BLITZBEAM].top    = static_cast<int>(Size / 4.0f),
    //                                        ShotRect[BLITZBEAM].right  = ShotRect[BLITZBEAM].left +
    //                                        static_cast<int>(Size / 2.0f);
    // ShotRect[BLITZBEAM].bottom = ShotRect[BLITZBEAM].top  + static_cast<int>(Size / 2.0f);
    ShotRect[BLITZBEAM].left = Size / 4;
    ShotRect[BLITZBEAM].top = Size / 4;
    ShotRect[BLITZBEAM].right = ShotRect[BLITZBEAM].left + Size / 2;
    ShotRect[BLITZBEAM].bottom = ShotRect[BLITZBEAM].top + Size / 2;

    projectiles.push_front(pNew);

    return true;
}

// --------------------------------------------------------------------------------------
// Remove all dead projectiles
// --------------------------------------------------------------------------------------

void ProjectileListClass::ClearDeadProjectiles() {
    auto iter = projectiles.begin();
    while (iter != projectiles.end()) {
        ProjectileClass* projectile = *iter;

        if (projectile->Damage > 0) {
            ++iter;
        } else {
#ifdef USE_NO_MEMPOOLING
            delete projectile;
#else
            projectile_pool.free(projectile);
#endif
            iter = projectiles.erase(iter);
        }
    }
}

// --------------------------------------------------------------------------------------
// Delete all projectiles in the list
// --------------------------------------------------------------------------------------

void ProjectileListClass::ClearAll() {
    lights.clear();
#ifdef USE_NO_MEMPOOLING
    for (auto& projectile: projectiles) {
        delete projectile;
    }
#else
    projectile_pool.reinit();
#endif
    projectiles.clear();
}

// --------------------------------------------------------------------------------------
// Delete all projectiles of a type
// --------------------------------------------------------------------------------------

void ProjectileListClass::ClearType(int Type) {
    auto iter = projectiles.begin();
    while (iter != projectiles.end()) {
        ProjectileClass* projectile = *iter;

        if (projectile->ShotArt != Type) {
            ++iter;
        } else {
#ifdef USE_NO_MEMPOOLING
            delete projectile;
#else
            projectile_pool.free(projectile);
#endif
            iter = projectiles.erase(iter);
        }
    }
}

// --------------------------------------------------------------------------------------
// Return the number of projectiles
// --------------------------------------------------------------------------------------

int ProjectileListClass::GetNumProjectiles() const {
    return projectiles.size();
}

// --------------------------------------------------------------------------------------
// Animate and Move All Proectiles in the List
// --------------------------------------------------------------------------------------

void ProjectileClass::UpdateCollisionRect() {
    if (ShotArt == SMARTBOMB) {
        ShotRect[ShotArt].right = ShotRect[ShotArt].bottom = (255 - Damage / 2) * 2;
    } else if (ShotArt == ELEKTROPAMPE || ShotArt == SPIDERLASER) {
        const auto view = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, true);
        const int left = -LeftExtension(xPos, view.left);
        if (ShotArt == ELEKTROPAMPE) {
            ShotRect[ShotArt] = {left, 0, RENDERWIDTH, 128};
        } else if (AnimCount < beamWarmup) {
            ShotRect[ShotArt] = {0, 0, 0, 0};
        } else {
            ShotRect[ShotArt] = {left, -100, 500, 100};
            Damage = 500;
        }
    }
}

void ProjectileListClass::DoProjectiles(bool draw) {
    ClearDeadProjectiles();

    for (auto& projectile: projectiles) {
        if (!Console.Showing) {
            projectile->Run();
        }
        if (projectile->Damage > 0) {
            if (draw)
                projectile->Render();

            if (!Console.Showing) {
                projectile->CheckCollision();
            }
        }
    }
}

void ProjectileListClass::DrawProjectiles() {
    for (auto *projectile : projectiles)
        projectile->Render();
}

// Capture each camera's visible effects before collision processing can retire a shot.
// Composite the queued glow in open air before foreground terrain covers it.
ProjectileListClass::LightSprite &ProjectileListClass::QueueLight(DirectGraphicsSprite &sprite,
        float x, float y, D3DCOLOR color, int size, int frame, float angle) {
    lights.push_back({&sprite, x, y, color, size, size, frame, angle});
    return lights.back();
}

void ProjectileListClass::DrawLights() {
    if (lights.empty())
        return;

    DirectGraphics.SetAdditiveMode();
    for (const auto &light : lights) {
        auto &sprite = *light.sprite;
        if (light.frame < 0 || light.frame >= sprite.itsXFrameCount * sprite.itsYFrameCount)
            continue;
        if (light.width > 0 && light.angle != 0.0f) {
            sprite.itsRect = sprite.itsPreCalcedRects[light.frame];
            sprite.RenderSpriteScaledRotated(light.x, light.y, light.width, light.height, light.angle, light.color);
        } else if (light.angle != 0.0f) {
            sprite.RenderSpriteRotated(light.x, light.y, light.angle, light.frame, light.color);
        } else if (light.width > 0) {
            sprite.RenderSpriteScaled(light.x, light.y, light.width, light.height, light.frame, light.color);
        } else {
            sprite.RenderSprite(light.x, light.y, light.frame, light.color, light.mirrored);
        }
    }
    lights.clear();
    DirectGraphics.SetColorKeyMode();
}
