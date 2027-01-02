// --------------------------------------------------------------------------------------
// The UFO
//
// flies from left to right and vice versa above the player and balloons
// --------------------------------------------------------------------------------------

#include "Boss_Ufo.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerUfo::GegnerUfo(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 4000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimEnde = 21;
    AnimSpeed = 1.0f;
    ChangeLight = Light;
    Destroyable = true;
    ActionDelay = 40.0f;
    SmokeDelay = 0.0f;
    OwnDraw = true;
    LastAction = -1;

    // DKS - Added initializer, after valgrind reported GEGNER::LAUFEN switch case in
    //      DoKI() was using this uninitialized:
    ShotDelay = 0.0f;

    TileEngine.MaxOneUps++;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerUfo::DoDraw() {
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, 0xFFFFFFFF);

    if (AlreadyDrawn == false) {
        DirectGraphics.SetAdditiveMode();
        Projectiles.LavaFlare.RenderSpriteRotated(xPos + 40.0f - TileEngine.XOffset,
                                                  yPos + 20.0f - TileEngine.YOffset, xPos * 0.5f,
                                                  0xFFFF2288);

        // DKS - This was commented out in original source code:
        //		Projectiles.LavaFlare.RenderSpriteRotated(xPos + 40.0f - TileEngine.XOffset,
        //									  yPos + 30.0f - TileEngine.YOffset,
        //									  360.0f - xPos * 0.5f, 0x88FFFF88);

        DirectGraphics.SetColorKeyMode();
    }

    AlreadyDrawn = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerUfo::DoKI() {
    const auto arena = TileEngine.HorizontalPlayfieldAt(static_cast<float>(Value1), true);
    SmokeDelay -= Timer.sync(1.0f);

    // Draw the health bar
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(4000, Energy);

    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        }
    }  // Animate

    // Center the level section on the boss as soon as it becomes visible
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(static_cast<float>(Value1), static_cast<float>(Value2));  // Center the camera on the boss
        yPos -= 300;                                   // and put boss out of the screen
        Handlung = GEGNER::INIT;

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(100.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Then the UFO smokes.
    if (Energy < 700 && GetRandom(5) == 0)
        PartikelSystem.PushPartikel(xPos + GetRandom(190), yPos + GetRandom(60) + 25, SMOKE);

    // Trigger the explosion when the boss runs out of health
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.5f;
        AnimEnde = 0;
        AnimCount = 1.0f;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // hovering above the player
    //
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::EINFLIEGEN && Handlung != GEGNER::EXPLODIEREN) {
        if (xPos + 100 < arena.center())
            xAcc = 3.0f;
        else
            xAcc = -3.0f;
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::INIT:  // Wait for the camera to center on the arena
        {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                // Bring the boss into view
                Handlung = GEGNER::EINFLIEGEN;
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Fly into view
        {
            Energy = 4000;
            DamageTaken = 0.0f;

            yPos += Timer.sync(8.0f);                 // Moving UFO Downwards
            if (yPos >= TileEngine.ScrolltoY + 100.0f)  // Far enough down?
            {
                yPos = TileEngine.ScrolltoY + 100.0f;
                Handlung = GEGNER::LAUFEN;
                // With constant acceleration the hover distance scales with speed squared.
                xSpeed = -35.0f * std::sqrt((arena.right - arena.left) / RENDERWIDTH);
            }
        } break;

        case GEGNER::LAUFEN:  // hovering above the player
        {
            // Flying down or up
            if (yPos < Value2 + 100)
                yPos += Timer.sync(5.0f);
            if (yPos > Value2 + 100)
                yPos -= Timer.sync(5.0f);

            // Little energy? Then spawn enemies
            // if (Energy <= 2000.0f)
            {
                ShotDelay -= Timer.sync(1.0f);

                if (ShotDelay < 0.0f) {
                    Gegner.PushGegner(xPos + 45.0f, yPos + 40.0f, FETTERAKETE, 360, 99, false);
                    Gegner.PushGegner(xPos + 135.0f, yPos + 40.0f, FETTERAKETE, 0, 99, false);
                    ShotDelay = 18.0f;
                    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(1000), SOUND::GRANATE);
                }
            }

            // Doing new action?
            //
            ActionDelay -= Timer.sync(1.0f);

            if (ActionDelay < 0.0f) {
                int j = GetRandom(3);

                while (j == LastAction)
                    j = GetRandom(3);

                LastAction = j;

                switch (j) {
                    case 0:
                        Handlung = GEGNER::SCHIESSEN;
                        break;
                    case 1:
                        Handlung = GEGNER::BOMBARDIEREN;
                        break;
                    case 2: {
                        Handlung = GEGNER::FALLEN;
                        ySpeed = 28.0f;
                        yAcc = -2.0f;
                        ShotDelay = 1.0f; // FIXME this one is overwritten below
                    } break;
                }

                ShotDelay = 10.0f; // FIXME move before the switch?
                ActionDelay = 60.0f;
            }
        } break;

        case GEGNER::SCHIESSEN:  // Shooting the player with a search shot
        {
            // Flying down
            if (yPos > Value2 + 50)
                yPos -= Timer.sync(5.0f);
            else
                yPos = Value2 + 50.0f;

            // Just floating around again?
            ActionDelay -= Timer.sync(1.0f);
            if (ActionDelay < 0.0f) {
                ActionDelay = 80.0f;
                Handlung = GEGNER::LAUFEN;
            }

            if (ShotDelay > 0.0f)
                ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay <= 0.0f) {
                SoundManager.PlayWave(50, 128, 14000 + SDL_rand(2000), SOUND::GOLEMSHOT);
                Projectiles.PushProjectile(xPos + 20.0f, yPos + 40.0f, SUCHSCHUSS2);
                Projectiles.PushProjectile(xPos + 165.0f, yPos + 40.0f, SUCHSCHUSS2);
                ShotDelay = 5.0f;
            }
        } break;

        case GEGNER::BOMBARDIEREN:  // Shooting at the player with a laser
        {
            // Flying up
            if (yPos > Value2 + 50)
                yPos -= Timer.sync(5.0f);
            else
                yPos = Value2 + 50.0f;

            // Just floating around again?
            ActionDelay -= Timer.sync(1.0f);
            if (ActionDelay < 0.0f) {
                ActionDelay = 60.0f;
                Handlung = GEGNER::LAUFEN;
            }

            if (ShotDelay > 0.0f)
                ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay <= 0.0f) {
                ShotDelay = 4.0f;

                SoundManager.PlayWave(100, 128, 10000 + SDL_rand(500), SOUND::LASERSHOT);

                Projectiles.PushProjectile(xPos + 100 - 21, yPos + 60, UFOLASER);
                PartikelSystem.PushPartikel(xPos + 100 - 80, yPos + 30, UFOLASERFLARE);
            }
        } break;

        case GEGNER::FALLEN: {
            // Finished with diving?
            if (ySpeed < -28.0f) {
                yAcc = 0.0f;
                ySpeed = 0.0f;
                ActionDelay = 30.0f;
                Handlung = GEGNER::LAUFEN;
            }
        } break;

        // UFO flies into the air
        case GEGNER::EXPLODIEREN: {
            Energy = 100.0f;
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180)),
                                            yPos + static_cast<float>(GetRandom(70) + 20), EXPLOSION_MEDIUM2);
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

                if (GetRandom(4) == 0)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180) - 40),
                                                yPos + static_cast<float>(GetRandom(40)), EXPLOSION_BIG);

                AnimCount = 2.0f;
            }

            if (ySpeed > 20.0f)
                ySpeed = 20.0f;

            // Then the UFO is completely disassembled.
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
                yAcc = 0.0f;
                ySpeed = 0.0f;
                Energy = 0.0f;
            }
        } break;

        default:
            break;
    }  // switch

    // Did the UFO touch the Hurrican?
    TestDamagePlayers(Timer.sync(20.0f));
}

// --------------------------------------------------------------------------------------
// UFO Explodes
// --------------------------------------------------------------------------------------

void GegnerUfo::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
    ShakeAtCenter(5.0f);

    // Shards
    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(190)),
                                    yPos + static_cast<float>(GetRandom(60) + 30), SPLITTER);

    Player[0].Score += 4000;
    Gegner.PushGegner(xPos + 80.0f, yPos + 20.0f, ONEUP, 0, 0, false);

    ScrolltoPlayeAfterBoss();
}
