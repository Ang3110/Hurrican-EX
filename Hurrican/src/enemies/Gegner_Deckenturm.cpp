// --------------------------------------------------------------------------------------
// The turret on the ceiling
//
// Hangs closed and invulnerable on the ceiling, and opens as soon as the player comes within range and
// then shoots in the direction of the player
// --------------------------------------------------------------------------------------

#include "Gegner_Deckenturm.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerDeckenturm::GegnerDeckenturm(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::UNVERWUNDBAR;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 50;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimSpeed = 1.0f;
    ChangeLight = Light;
    Destroyable = true;
    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerDeckenturm::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        case GEGNER::UNVERWUNDBAR:  // Cannon hangs on the ceiling and waits
                                   // Until the player comes within his reach
        {
            DamageTaken = 0.0f;               // Also not red light
            Destroyable = false;              // Enemy becomes invulnerable
            if (PlayerAbstand() <= Value2 &&  // Players in sight? then open
                pAim->ypos + 70 >= yPos) {
                Destroyable = true;  // Enemies become vulnerable
                Handlung = GEGNER::OEFFNEN;
                AnimPhase = 1;
                AnimStart = 0;
                AnimEnde = 10;
                AnimCount = 0.0f;
            }
        } break;

        case GEGNER::OEFFNEN: {
            if (AnimPhase == AnimStart)  // Finished with opening?
            {
                Handlung = GEGNER::VERFOLGEN;
                AnimPhase = 10;
                AnimEnde = AnimPhase;
                AnimStart = AnimPhase;
                AnimCount = 0;
                AnimSpeed = static_cast<float>(Value1);
            }
        } break;

        case GEGNER::SCHLIESSEN: {
            if (AnimPhase == AnimStart)  // Finished with closing?
            {
                Handlung = GEGNER::UNVERWUNDBAR;
                AnimEnde = 0;
                AnimStart = 0;
            }
        } break;

        case GEGNER::VERFOLGEN:  // The player will be played or, if necessary,
        {
            // folding back together
            // Depending on the angle to the player, align the cannon correctly

            // Hypotenuse
            float d1 = static_cast<float>(PlayerAbstand());

            // Ankathete
            float d2 = (pAim->xpos + pAim->CollideRect.left + (pAim->CollideRect.right - pAim->CollideRect.left) / 2) -
                 (xPos + GegnerRect[GegnerArt].right / 2);

            // DKS - Use new Rad/Deg macros:
            // Winkel = (d2/d1)*180/PI;
            Winkel = RadToDeg(d2 / d1);

            AnimPhase = static_cast<int>(16.0f - Winkel / 12.0f);

            // Do not go beyond the lateral border
            AnimPhase = std::clamp(AnimPhase, 10, 21);

            AnimEnde = AnimPhase;
            AnimStart = AnimPhase;

            // Fire
            if (AnimCount == 0.0f) {
                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // float w = Winkel * PI / 180.0f;
                // Projectiles.PushProjectile(xPos + 10 + static_cast<float>(sin(w) * 20.0f),
                //                             yPos + 5 + static_cast<float>(cos(w) * 30.0f), SUCHSCHUSS);
                Projectiles.PushProjectile(xPos + 10.0f + (sin_deg(Winkel) * 20.0f),
                                           yPos + 5.0f + (cos_deg(Winkel) * 30.0f), SUCHSCHUSS);
            }

            if (PlayerAbstand() > Value2 ||  // Players out of sight? Then close
                pAim->ypos + 70 < yPos) {
                Handlung = GEGNER::SCHLIESSEN;
                AnimStart = 0;
                AnimPhase = 22;
                AnimEnde = 30;
                AnimSpeed = 1.0f;
                AnimCount = 0.0f;
            }
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Ceiling tower exploded
// --------------------------------------------------------------------------------------

void GegnerDeckenturm::GegnerExplode() {
    // Explosion
    PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 10.0f, EXPLOSION_MEDIUM2);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 200;
}
