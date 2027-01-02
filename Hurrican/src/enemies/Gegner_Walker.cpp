// --------------------------------------------------------------------------------------
// The Walker
//
// Runs until he comes to a wall and then turns back and shoots as soon as he has a certain distance from
// the game, straight ahead, runs one step further, shoots again etc.
// --------------------------------------------------------------------------------------

#include "Gegner_Walker.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerWalker::GegnerWalker(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    AnimStart = 0;
    AnimEnde = 11;
    AnimSpeed = 0.5f;
    xSpeed = 10.0f;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    ShotDelay = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerWalker::DoKI() {
    SimpleAnimation();

    // Reverse direction on a wall collision
    if (BlickRichtung == DirectionEnum::LINKS)
        if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) {
            BlickRichtung = DirectionEnum::RECHTS;
            xSpeed = 10.0f;

            if (Handlung == GEGNER::WATSCHELN)
                Energy = 0;
        }

    if (BlickRichtung == DirectionEnum::RECHTS)
        if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) {
            BlickRichtung = DirectionEnum::LINKS;
            xSpeed = -10.0f;

            if (Handlung == GEGNER::WATSCHELN)
                Energy = 0;
        }

    // Run towards the player when shot
    //
    if (DamageTaken > 0 && Handlung != GEGNER::WATSCHELN && Handlung != GEGNER::SPRINGEN) {
        if (pAim->xpos < xPos) {
            BlickRichtung = DirectionEnum::LINKS;
            xSpeed = -10.0f;
        } else {
            BlickRichtung = DirectionEnum::RECHTS;
            xSpeed = 10.0f;
        }
    }

    // Player can hop Walker on the pear
    //
    if (Handlung != GEGNER::WATSCHELN && Handlung != GEGNER::SPRINGEN)
        PlattformTest(GegnerRect[GegnerArt]);

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Run normally and shoot every now and then
        {
            // Check if the walker falls down
            if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
                Handlung = GEGNER::FALLEN;
                yAcc = 4.0f;
            }

            // Shooting at a certain minimum distance
            if (PlayerAbstand() <= 220 && ((BlickRichtung == DirectionEnum::LINKS && pAim->xpos + 45 <= xPos) ||
                                           (BlickRichtung == DirectionEnum::RECHTS && pAim->xpos - 45 >= xPos))) {
                ShotDelay -= Timer.sync(1.0f);

                if (ShotDelay <= 0.0f) {
                    ShotDelay = static_cast<float>(10 + GetRandom(5));
                    AnimStart = 12;
                    AnimPhase = 12;
                    AnimEnde = 20;
                    xSpeed = 0.0f;
                    Handlung = GEGNER::SCHIESSEN;
                }
            }
        } break;

        case GEGNER::SCHIESSEN:  // Enemy shoots at the player and runs
        {
            xSpeed = 0.0f;

            if (AnimPhase == AnimStart &&  // Continue to run
                AnimCount == 0.0f) {
                Handlung = GEGNER::LAUFEN;
                AnimStart = 0;
                AnimPhase = 0;
                AnimEnde = 11;
                xSpeed = static_cast<float>(10 * Direction::asInt(BlickRichtung));
            }

            // Delivering projectile
            if (AnimPhase == 17 && AnimCount == 0.0f) {
                SoundManager.PlayWave(100, 128, 18000 + SDL_rand(2000), SOUND::LASERSHOT);

                if (BlickRichtung == DirectionEnum::LINKS)
                    Projectiles.PushProjectile(xPos - 18.0f, yPos + 23.0f, WALKER_LASER);
                else
                    Projectiles.PushProjectile(xPos + 30.0f, yPos + 23.0f, WALKER_LASER2);
            }
        } break;

        case GEGNER::WATSCHELN:  // Walker is hit and takes off
        {
            // Check if the walker falls down
            if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
                Handlung = GEGNER::SPRINGEN;
                yAcc = 3.0f;
            }
        } break;

        case GEGNER::FALLEN:  // Normally falling down
        {
            // Not too high speed
            if (ySpeed > 25.0f)
                ySpeed = 25.0f;

            // Check if the walker comes to the floor
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
                Handlung = GEGNER::LAUFEN;
                yAcc = 0.0f;
                ySpeed = 0.0f;
            }
        } break;

        case GEGNER::SPRINGEN:  // Category covered
        {
            // Not too high speed
            if (ySpeed > 30.0f)
                ySpeed = 30.0f;

            // Check if the walker comes to the floor
            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)) {
                Handlung = GEGNER::WATSCHELN;
                yAcc = 0.0f;
                ySpeed = 0.0f;
                xSpeed = static_cast<float>(25 * Direction::asInt(BlickRichtung));
            }
        } break;

        default:
            break;
    }  // switch

    // Player can jump on the walker's head
    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].Handlung != PlayerActionEnum::RADELN &&
                Player[i].Handlung != PlayerActionEnum::RADELN_FALL &&
                Player[i].yspeed >= 0.0f) {
            if (Player[i].AufPlattform == this) {
                // Let the players jump
                Player[i].AufPlattform = nullptr;
                Player[i].JumpPossible = false;
                Player[i].AnimPhase = 2;
                Player[i].Handlung = PlayerActionEnum::SPRINGEN;
                Player[i].JumpStart = Player[i].ypos;
                Player[i].yspeed = -PLAYER_MAXJUMPSPEED;
                Player[i].JumpAdd = 0.0f;

                AnimSpeed = 0.3f;
                AnimPhase = 20;
                AnimStart = 20;
                AnimEnde = 31;
                Handlung = GEGNER::SPRINGEN;

                xSpeed = 0.0f;
                ySpeed = -30.0f;
                yAcc = 5.0f;

                SoundManager.PlayWave(100, 128, 11025, SOUND::WALKERGIGGLE);
                yPos -= 5.0f;
            }
        }

    // Test whether the player has touched the walker
    if (Handlung != GEGNER::WATSCHELN && Handlung != GEGNER::SPRINGEN)
        TestDamagePlayers(Timer.sync(4.0f), false);
}

// --------------------------------------------------------------------------------------
// Walker Explodes
// --------------------------------------------------------------------------------------

void GegnerWalker::GegnerExplode() {
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(45)),
                                    yPos - 20.0f + static_cast<float>(GetRandom(45)), EXPLOSION_MEDIUM2);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 100;
}
