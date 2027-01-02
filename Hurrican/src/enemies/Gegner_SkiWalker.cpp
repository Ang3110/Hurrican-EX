// --------------------------------------------------------------------------------------
// The Luke... SkiWalker
//
// Stop on skis through the area
// --------------------------------------------------------------------------------------

#include "Gegner_SkiWalker.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSkiWalker::GegnerSkiWalker(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 25;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    xSpeed = 20.0f;
    ySpeed = 0.0f;
    yAcc = 0.0f;
    AnimSpeed = 1.0f;
    AnimEnde = 11;
    ShotDelay = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSkiWalker::DoKI() {
    SimpleAnimation();

    // And turn the wall around.
    if ((blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) && xSpeed > 0.0f) {
        if (Handlung == GEGNER::WATSCHELN && blockr & BLOCKWERT_WAND)
            Energy = 0;

        BlickRichtung = DirectionEnum::LINKS;
        xSpeed = -xSpeed;
    }

    if ((blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) && xSpeed < 0.0f) {
        if (Handlung == GEGNER::WATSCHELN && blockl & BLOCKWERT_WAND)
            Energy = 0;

        BlickRichtung = DirectionEnum::RECHTS;
        xSpeed = -xSpeed;
    }

    // Serve as a platform because you can hop on it (you can even 'ride' on it)
    PlattformTest(GegnerRect[GegnerArt]);

    // Players jumped on it?
    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == this && (Handlung == GEGNER::LAUFEN || Handlung == GEGNER::FALLEN) &&
                Player[i].Handlung != PlayerActionEnum::RADELN &&
                Player[i].Handlung != PlayerActionEnum::RADELN_FALL &&
                Player[i].Handlung != PlayerActionEnum::SACKREITEN &&
                Player[i].Handlung != PlayerActionEnum::DREHEN && Player[i].yspeed > 0.0f) {
            // Let the players jump
            Player[i].JumpPossible = false;
            Player[i].AnimPhase = 0;
            Player[i].Handlung = PlayerActionEnum::SPRINGEN;
            Player[i].JumpStart = Player[i].ypos;
            Player[i].yspeed = -PLAYER_MAXJUMPSPEED;
            Player[i].JumpAdd = 0.0f;

            AnimSpeed = 0.4f;
            Handlung = GEGNER::SPRINGEN;

            xSpeed = 0.0f;
            ySpeed = -30.0f;
            yAcc = 5.0f;

            SoundManager.PlayWave(100, 128, 11025, SOUND::WALKERGIGGLE);
        }

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Race through the area
        {
            // Falling down
            if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
                yAcc = 5.0f;
                yPos--;
                Handlung = GEGNER::FALLEN;
            }

            // Shooting at a certain minimum distance
            if (PlayerAbstand() <= 220 && ((BlickRichtung == DirectionEnum::LINKS && pAim->xpos + 45 <= xPos) ||
                                           (BlickRichtung == DirectionEnum::RECHTS && pAim->xpos - 45 >= xPos))) {
                ShotDelay -= Timer.sync(1.0f);

                if (ShotDelay <= 0.0f) {
                    ShotDelay = static_cast<float>(10 + GetRandom(5));
                    SoundManager.PlayWave(100, 128, 18000 + SDL_rand(2000), SOUND::LASERSHOT);

                    if (BlickRichtung == DirectionEnum::LINKS)
                        Projectiles.PushProjectile(xPos - 18.0f, yPos + 9.0f, WALKER_LASER);
                    else
                        Projectiles.PushProjectile(xPos + 40.0f, yPos + 9.0f, WALKER_LASER2);
                }
            }
        } break;

        case GEGNER::FALLEN: {
            // Landed
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
                if (ySpeed > 0.0f)
                    ySpeed = -ySpeed / 2;
                if (ySpeed > -2.0f) {
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                    Handlung = GEGNER::LAUFEN;
                }
            }
        } break;

        case GEGNER::SPRINGEN:  // Category covered
        {
            // Not too high speed
            if (ySpeed > 38.0f)
                ySpeed = 38.0f;

            // Check if the walker comes to the floor
            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)) {
                Handlung = GEGNER::WATSCHELN;
                yAcc = 0.0f;
                ySpeed = 0.0f;
                xSpeed = 43.0f * Direction::asInt(BlickRichtung);
            }
        } break;

        case GEGNER::WATSCHELN:  // Walker is hit and takes off
        {
            if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
                yAcc = 1.6f;
                Handlung = GEGNER::SPRINGEN;
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the walker
    if (Handlung != GEGNER::WATSCHELN && Handlung != GEGNER::SPRINGEN)
        TestDamagePlayers(Timer.sync(4.0f), false);
}

// --------------------------------------------------------------------------------------
// SkiWalker Explodes
// --------------------------------------------------------------------------------------

void GegnerSkiWalker::GegnerExplode() {
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(45)),
                                    yPos - 20.0f + static_cast<float>(GetRandom(45)), EXPLOSION_MEDIUM2);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 100;

    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == this)
            Player[i].AufPlattform = nullptr;
}
