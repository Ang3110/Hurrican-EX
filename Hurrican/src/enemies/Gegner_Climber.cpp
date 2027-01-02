// --------------------------------------------------------------------------------------
// The Climbing Spider
//
// Climbs around the back of the wall and turns towards Hurrican
// --------------------------------------------------------------------------------------

#include "Gegner_Climber.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerClimber::GegnerClimber(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    Energy = 20;
    AnimSpeed = 0.5f;
    ChangeLight = Light;
    Destroyable = true;
    AnimPhase = 3;
    AnimStart = 3;
    AnimEnde = 13;
    Value1 = Wert1;
    Value2 = Wert2;
    rot = 0.0f;
    shotdelay = 10.0f;
    OwnDraw = true;

    // From the spinning machine? Then, at first, shoot by chance
    if (Wert1 == 99) {
        rot = static_cast<float>((360 + GetRandom(50) - 50) % 360);
    }

    rotspeed = static_cast<float>(GetRandom(8) + 3) / 2.0f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerClimber::DoDraw() {
    // Spider rendering
    //
    pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                  yPos - TileEngine.YOffset, rot, AnimPhase,
                                                  0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerClimber::DoKI() {
    blocku = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]);

    // Advance the animation timer
    AnimCount += Timer.getSpeedFactor();

    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter

        if (Handlung == GEGNER::LAUFEN) {
            AnimPhase--;                 // Advance to the next animation frame
            if (AnimPhase <= AnimStart)  // Has the animation finished?
                AnimPhase = AnimEnde;    // Restart the animation
        } else if (Handlung == GEGNER::SCHIESSEN) {
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Animation from the end? Then run again
            {
                Handlung = GEGNER::LAUFEN;
                AnimPhase = 3;
                AnimStart = 3;
                AnimEnde = 13;
            }
        }
    }  // Animate

    // Update the current action
    switch (Handlung) {
        // Target enemies at the beginning once on players if value1 is not 99
        //
        case GEGNER::INIT: {
            if (Value1 != 99) {

                // Compute the distances
                float dx = (xPos + 25.0f) - (pAim->xpos + 35.0f);
                float dy = (yPos + 18.0f) - (pAim->ypos + 20.0f);

                // Prevent division by zero
                if (dy == 0.0f)
                    dy = 0.01f;

                // DKS - fixed uninitialized var warning:
                // float w, winkel;

                // DKS - converted to float, macro:
                // w = static_cast<float>(atan(dx / dy) * 360.0f / (D3DX_PI * 2));
                float w = RadToDeg(atanf(dx / dy));
                float winkel = w;

                if (dx >= 0.0f && dy >= 0.0f)
                    winkel = w;
                else if (dx > 0 && dy < 0.0f)
                    winkel = 180.0f + w;
                else if (dx < 0.0f && dy > 0.0f)
                    winkel = 360.0f + w;
                else if (dx < 0.0f && dy < 0.0f)
                    winkel = 180.0f + w;

                winkel = 360.0f - winkel;
                rot = winkel;
            } else
                rot = 0;

            Handlung = GEGNER::LAUFEN;

        } break;

        case GEGNER::LAUFEN: {
            // Turn the enemy toward the player
            //

            // Compute the distances
            float dx = (xPos + 25.0f) - (pAim->xpos + 35.0f);
            float dy = (yPos + 18.0f) - (pAim->ypos + 40.0f);

            // Prevent division by zero
            if (dy == 0.0f)
                dy = 0.01f;

            // DKS - fixed uninitialized var warning:
            // float w, winkel;

            // DKS - converted to float:
            // w = static_cast<float>(atan(dx / dy) * 360.0f / (D3DX_PI * 2));
            float w = RadToDeg(atanf(dx / dy));
            float winkel = w;

            if (dx >= 0.0f && dy >= 0.0f)
                winkel = w;
            else if (dx > 0.0f && dy < 0.0f)
                winkel = 180.0f + w;
            else if (dx < 0.0f && dy > 0.0f)
                winkel = 360.0f + w;
            else if (dx < 0.0f && dy < 0.0f)
                winkel = 180.0f + w;

            winkel = 360.0f - winkel;

            // Let the spider from the spinning machine run a bit to the right
            if (Value1 == 99) {
                if (xPos - TileEngine.XOffset < 250.0f && winkel > 75.0f)
                    winkel = 75.0f;
            }

            // Spider rotating
            //
            float inc = rotspeed;
            if (PlayerAbstand() > 150)
                inc = rotspeed * 2.0f;
            if (PlayerAbstand() > 250)
                inc = rotspeed * 3.0f;

            // Rotate faster on the wall
            if (blocko & BLOCKWERT_WAND || blocku & BLOCKWERT_WAND || blockl & BLOCKWERT_WAND ||
                blockr & BLOCKWERT_WAND)
                inc *= 5.0f;

            if (rot < winkel)
                rot += Timer.sync(inc);
            if (rot > winkel)
                rot -= Timer.sync(inc);

            // Go straight to the player?
            if (PlayerAbstand() > 300 && Value1 != 99)
                rot = winkel;

            // Track players accordingly
            //
            if (PlayerAbstand() < 1000)

            {
                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // xSpeed = float ( sin(rot * D3DX_PI / 180.0f) * 7.5f);
                // ySpeed = float (-cos(rot * D3DX_PI / 180.0f) * 7.5f);
                xSpeed = sin_deg(rot) * 7.5f;
                ySpeed = -cos_deg(rot) * 7.5f;
            } else {
                xSpeed = 0;
                ySpeed = 0;
            }

            // Stopping on the wall
            if (xSpeed < 0.0f && (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND))
                xSpeed = 0.0f;

            if (xSpeed > 0.0f && (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND))
                xSpeed = 0.0f;

            if (ySpeed < 0.0f && (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND))
                ySpeed = 0.0f;

            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND))
                ySpeed = 0.0f;

            shotdelay -= Timer.sync(1.0f);

            // Projectile counter below and viewing angle towards the player?
            // Then shoot
            if (shotdelay < 0.0f && Value1 != 99 && abs(static_cast<int>(winkel - rot)) < 10 && PlayerAbstand() < 350) {
                shotdelay = static_cast<float>(GetRandom(10) + 10);
                Handlung = GEGNER::SCHIESSEN;
                AnimPhase = 0;
                AnimEnde = 3;
                AnimStart = 0;
                xSpeed = 0.0f;
                ySpeed = 0.0f;

                Projectiles.PushProjectile(xPos + 21.0f, yPos + 13.0f, SUCHSCHUSS);
                SoundManager.PlayWave(100, 128, 15000 + SDL_rand(2000), SOUND::CANON);
            }
        } break;

        case GEGNER::FALLEN: {
            rot += Timer.sync(static_cast<float>(Value2));

            clampAngle(rot);

            // Bumbling on the wall?
            //
            if (blocko & BLOCKWERT_WAND || blocku & BLOCKWERT_WAND || blockl & BLOCKWERT_WAND ||
                blockr & BLOCKWERT_WAND)
                Energy = 0.0f;

            shotdelay -= Timer.sync(1.0f);

            if (shotdelay < 0.0f) {
                shotdelay = Timer.sync(0.2f);
                PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(5)),
                                            yPos + 15.0f + static_cast<float>(GetRandom(5)), ROCKETSMOKE);
            }
        } break;
    }

    // Touching the player?
    //
    if (Handlung != GEGNER::FALLEN)
        TestDamagePlayers(Timer.sync(4.0f));

    // The spider is cracked?
    // Then create explosion and let spider sail out ;
    //
    if (Energy <= 0.0f && Handlung != GEGNER::FALLEN) {
        Energy = 100.0f;
        Handlung = GEGNER::FALLEN;
        xSpeed = static_cast<float>(GetRandom(15)) - 7.0f, ySpeed = -static_cast<float>(GetRandom(8)) - 8.0f;
        yAcc = 3.0f;

        // Set rotational speed when falling down
        //
        Value2 = GetRandom(20) + 20;

        // possibly negative (turning the other direction)
        //
        if (GetRandom(2) == 0)
            Value2 *= -1;

        SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
        PartikelSystem.PushPartikel(xPos + 5.0f, yPos, EXPLOSION_MEDIUM2);

        shotdelay = 1.0f;
    }
}

// --------------------------------------------------------------------------------------
// Climber Explodes
// --------------------------------------------------------------------------------------

void GegnerClimber::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
    PartikelSystem.PushPartikel(xPos + 5.0f, yPos, EXPLOSION_MEDIUM2);

    for (int i = 0; i < 10; i++) {
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(40)),
                                    yPos + static_cast<float>(GetRandom(30)), SPIDERSPLITTER);
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(40)),
                                    yPos + static_cast<float>(GetRandom(30)), FUNKE);
    }

    Player[0].Score += 250;
}
