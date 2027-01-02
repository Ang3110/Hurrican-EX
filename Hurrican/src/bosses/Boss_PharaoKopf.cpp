// --------------------------------------------------------------------------------------
// The Pharaoh's head Endeemy
//
// rams laterally against the walls and tries to crush the Hurrican if necessary let stones trickle from
// the ceiling
// --------------------------------------------------------------------------------------

#include "Boss_PharaoKopf.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPharaoKopf::GegnerPharaoKopf(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;

    Energy = 6000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    AnimCount = 100.0f;  // Counter for Special Action
    Destroyable = true;
    TestBlock = false;
}

bool GegnerPharaoKopf::Links() {
    // The head fills the stone chamber above the player's side passage.
    int const limit = Value1 + BORDER;
    if (static_cast<int>(xPos) < limit) {
        xPos = static_cast<float>(limit);
        return true;
    }

    return false;
}

bool GegnerPharaoKopf::Rechts() {
    int const limit = Value1 + 652 - BORDER;
    if (static_cast<int>(xPos) + GegnerRect[GegnerArt].right > limit) {
        xPos = static_cast<float>(limit - GegnerRect[GegnerArt].right);
        return true;
    }

    return false;
}

bool GegnerPharaoKopf::Unten() {
    int const limit = Value2 + RENDERHEIGHT - BORDER2;
    if (static_cast<int>(yPos) + GegnerRect[GegnerArt].bottom > limit) {
        yPos = static_cast<float>(limit - GegnerRect[GegnerArt].bottom);
        return true;
    }

    return false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPharaoKopf::DoKI() {
    // Draw the health bar
    if (Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(6000, Energy);

    // The locked arena constrains the player's origin at Value2. Stop the
    // upward attack when the rider runs out of headroom, before carrying
    // into a ceiling tile would release the rider and lose the impact.
    float ceiling = static_cast<float>(Value2);
    if (Handlung == GEGNER::CRUSHEN && ySpeed < 0.0f) {
        for (int p = 0; p < NUMPLAYERS; ++p) {
            const auto &rider = Player[p];
            if (rider.AufPlattform == this && CoopPlayerReady(rider))
                ceiling = std::max(ceiling, static_cast<float>(Value2 + rider.CollideRect.bottom));
        }
    }
    const bool atCeiling = Handlung == GEGNER::CRUSHEN && ySpeed < 0.0f && yPos <= ceiling;
    if (!atCeiling)
        PlattformTest(GegnerRect[GegnerArt]);

    //----- Pharaoh's movement code

    // Keep Temple's original left edge on screen. The centered widescreen
    // margin would otherwise reveal the blocked approach under the wall.
    // Value1 stays in world coordinates for the head and player collisions.
    const float cameraX = Value1 - (TileEngine.IsTempleLevel ? DirectGraphics.InterfaceLeft() : 0.0f);
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(cameraX, static_cast<float>(Value2));

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    } else if (TileEngine.IsTempleLevel && TileEngine.ScrolltoX != cameraX &&
               (TileEngine.Zustand == TileStateEnum::SCROLLTOLOCK || TileEngine.Zustand == TileStateEnum::LOCKED)) {
        // The output aspect ratio can change in the pause menu.
        TileEngine.ScrolltoX = cameraX;
        if (TileEngine.Zustand == TileStateEnum::LOCKED)
            TileEngine.XOffset = cameraX;
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(100.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Does the pharaoh's head run out of energy?
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.0f;
        AnimCount = 20.0f;

        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);
        SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAODIE);

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // Keep the collision boundary aligned with the boss's left stop.
    const float arenaLeft = static_cast<float>(Value1 + BORDER);
    if (Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN) {
        for (int p = 0; p < NUMPLAYERS; ++p) {
            auto &player = Player[p];
            if (CoopPlayerReady(player))
                player.xpos = std::max(player.xpos, arenaLeft - player.CollideRect.left);
        }
    }

    const auto &body = GegnerRect[GegnerArt];
    const auto touchesBody = [&](const PlayerClass &player) {
        return CoopPlayerReady(player) && player.AufPlattform != this &&
               player.ypos + player.CollideRect.bottom > yPos + body.top &&
               SpriteCollision(xPos, yPos, body, player.xpos, player.ypos, player.CollideRect);
    };

    if (Energy >= 3000 && AnimPhase > 1)
        AnimPhase = 0;

    // Half of the energy lost? Then pointing cracks and briefly flying chunks
    if (Energy < 3000 && AnimPhase < 2) {
        AnimPhase = 2;

        // Bros
        for (int i = 0; i < 100; i++) {
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);
        }

        SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);
        SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAODIE);
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::NOTVISIBLE:  // Wait for the camera to center on the arena
        {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                // Bring the boss into view
                Handlung = GEGNER::EINFLIEGEN;

                AnimCount = 1.0f;
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Enemy comes out of the ground
        {
            Energy = 6000;
            DamageTaken = 0.0f;

            yPos -= Timer.sync(4.5f);  // The Pharaoh is slow to appear.

            AnimCount -= Timer.sync(1.0f);

            // Ground seething where it appears
            if (AnimCount <= 0.0f) {
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(230) - 30),
                                            static_cast<float>(Value2 + 400 + GetRandom(12)),
                                            SMOKEBIG);
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(230) - 12),
                                            static_cast<float>(Value2 + 405 + GetRandom(12)),
                                            ROCKSPLITTER);
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(230) - 12),
                                            static_cast<float>(Value2 + 410 + GetRandom(12)),
                                            ROCKSPLITTERSMALL);

                AnimCount += 0.2f;
            }

            float const limit = static_cast<float>(Value2 + RENDERHEIGHT - BORDER2 - GegnerRect[GegnerArt].bottom);
            if (yPos <= limit)  // Far enough down?
            {
                yPos = limit;
                SoundManager.PlayWave(100, 128, 8000, SOUND::STONEFALL);

                Handlung = GEGNER::LAUFEN;
            }
        } break;

        case GEGNER::LAUFEN:  // Slide towards the player
        {
            xSpeed = xAcc = ySpeed = yAcc = 0.0f;
            const bool hasRider = std::any_of(Player, Player + NUMPLAYERS,
                [this](const PlayerClass &player) { return player.AufPlattform == this; });
            if (hasRider) {
                ySpeed = -10.0f;
                yAcc = -3.0f;
            } else {
                xSpeed = pAim->xpos < xPos ? -1.0f : 1.0f;
                if (std::any_of(Player, Player + NUMPLAYERS, touchesBody))
                    xSpeed = -xSpeed;
                xAcc = 3.0f * xSpeed;
            }
            Handlung = GEGNER::CRUSHEN;
        } break;

        case GEGNER::CRUSHEN:  // Clapping on the wall and stopping on the wall =
        {
            // Particles on the ground
            if (ySpeed == 0)
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                            yPos + 210.0f, ROCKSPLITTERSMALL);

            // Only the leading face can pin a player. A rider is already
            // carried by PlattformTest, even when the other player is hit.
            const auto pushSide = [&](bool left) {
                for (int p = 0; p < NUMPLAYERS; ++p) {
                    auto &player = Player[p];
                    const float center = player.xpos + (player.CollideRect.left + player.CollideRect.right) * 0.5f;
                    if (!touchesBody(player) || (center < xPos + body.right * 0.5f) != left)
                        continue;
                    const float target = std::max(arenaLeft - player.CollideRect.left,
                                                  player.xpos + Timer.sync(xSpeed));
                    player.xpos = TileEngine.ClipWallMotion(player.xpos, target, player.ypos, player.CollideRect, true);
                }
            };
            const auto crushSide = [&](bool left) {
                for (int p = 0; p < NUMPLAYERS; ++p) {
                    auto &player = Player[p];
                    const float edge = left ? player.xpos + player.CollideRect.left - xPos :
                                              xPos + body.right - player.xpos - player.CollideRect.right;
                    if (edge < player.CollideRect.right - player.CollideRect.left && touchesBody(player))
                        player.DamagePlayer(1000.0f);
                }
            };

            if (xSpeed < 0) {
                pushSide(true);
                // Come to the wall?
                if (Links()) {
                    xSpeed = 0.0f;
                    xAcc = 0.0f;

                    for (int p = 0; p < NUMPLAYERS; p++)
                        Player[p].PlayFeedback(FFE_MEDIUMRUMBLE);

                    for (int i = 0; i < 20; i++) {
                        PartikelSystem.PushPartikel(xPos - 10.0f,
                                                    yPos - 30.0f + static_cast<float>(GetRandom(224)), SMOKEBIG);
                        PartikelSystem.PushPartikel(xPos - 10.0f,
                                                    yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
                        PartikelSystem.PushPartikel(xPos - 10.0f,
                                                    yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);
                    Handlung = GEGNER::CRUSHENERHOLEN;
                    AnimCount = 10.0f;

                    // Did Hurrican get caught?
                    crushSide(true);

                    // Shake the camera
                    ShakeAtCenter(3);
                }
            }

            // Slide to the wall on the right?
            if (xSpeed > 0) {
                pushSide(false);
                // Come to the wall?
                if (Rechts()) {
                    for (int p = 0; p < NUMPLAYERS; p++)
                        Player[p].PlayFeedback(FFE_MEDIUMRUMBLE);

                    xSpeed = 0.0f;
                    xAcc = 0.0f;
                    for (int i = 0; i < 20; i++) {
                        PartikelSystem.PushPartikel(xPos + 175.0f,
                                                    yPos - 30.0f + static_cast<float>(GetRandom(224)), SMOKEBIG);
                        PartikelSystem.PushPartikel(xPos + 212.0f,
                                                    yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
                        PartikelSystem.PushPartikel(xPos + 212.0f,
                                                    yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);
                    Handlung = GEGNER::CRUSHENERHOLEN;
                    AnimCount = 10.0f;

                    // Did Hurrican get caught?
                    crushSide(false);

                    // Shake the camera
                    ShakeAtCenter(3);
                }
            }

            // Come to the ceiling?
            if (ySpeed < 0) {
                if (atCeiling) {
                    for (int i = 0; i < 20; i++) {
                        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(224)),
                                                    yPos, SMOKEBIG);
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                                    yPos + 10.0f, ROCKSPLITTER);
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                                    yPos + 10.0f, ROCKSPLITTERSMALL);
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);
                    yPos = ceiling;
                    ySpeed = 5.0f;
                    yAcc = 10.0f;

                    for (int p = 0; p < NUMPLAYERS; p++) {
                        if (Player[p].AufPlattform == this) {
                            Player[p].DamagePlayer(200.0f);
                            Player[p].AufPlattform = nullptr;
                        }
                    }

                    // Shake the camera
                    ShakeAtCenter(3);
                }
            } else

                // Come to the ground?
                if (ySpeed > 0.0f) {
                // Did Hurrican get caught?
                for (int p = 0; p < NUMPLAYERS; p++)
                    if (touchesBody(Player[p]) && Player[p].ypos + Player[p].CollideRect.top > yPos + body.bottom * 0.5f) {
                        Player[p].DamagePlayer(25.0f);

                        // Flying high again
                        ySpeed = -10.0f;
                        yAcc = -3.0f;
                    }

                if (Unten()) {
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                    for (int i = 0; i < 20; i++) {
                        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(224)),
                                                    yPos + 170.0f, SMOKEBIG);
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                                    yPos + 220.0f, ROCKSPLITTER);
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                                    yPos + 220.0f, ROCKSPLITTERSMALL);
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);
                    TileEngine.BlockUnten(xPos, yPos, xPos, yPos, GegnerRect[GegnerArt]);
                    AnimCount = 20.0f;
                    Handlung = GEGNER::CRUSHENERHOLEN;
                }
                // Shake the camera
                ShakeAtCenter(3);
            }
        } break;

        case GEGNER::CRUSHENERHOLEN: {
            // Counting Down Recreation Counters
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f) {
                int j = GetRandom(3);

                // Fire now?
                if (j == 0 && AnimPhase > 1) {
                    Handlung = GEGNER::SCHIESSEN;
                    AnimPhase = 3;
                    AnimCount = 8.0f;
                } else
                    j = GetRandom(2) + 1;

                // Can stones trickle from the ceiling?
                if (j == 1) {
                    // Jumping
                    ySpeed = -10.0f;
                    yAcc = 2.0f;

                    // Evil cuckold
                    if (AnimPhase == 0)
                        AnimPhase = 1;
                    else
                        AnimPhase = 3;

                    Handlung = GEGNER::SPECIAL;
                    TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]);
                }

                // Crushing again
                bool PlayerOn = false;
                for (int p = 0; p < NUMPLAYERS; p++)
                    if (Player[p].AufPlattform == this)
                        PlayerOn = true;

                if (j == 2 || PlayerOn) {
                    Handlung = GEGNER::LAUFEN;

                    if (j == 2)
                        SoundManager.PlayWave(100, 128, 8000, SOUND::STONEFALL);
                }
            }
        } break;

        case GEGNER::SPECIAL:  // Boss hops up and down, letting stones trickle from the ceiling
        {
            if (Unten() && ySpeed > 0.0f) {
                // The stones appear
                Gegner.PushGegner(pAim->xpos, static_cast<float>(Value2), FALLINGROCK, 0, 0, false);

                // Particles under Boss
                for (int i = 0; i < 20; i++) {
                    PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(224)),
                                                yPos + 170.0f, SMOKEBIG);
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                                yPos + 220.0f, ROCKSPLITTER);
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                                yPos + 220.0f, ROCKSPLITTERSMALL);
                }

                SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);

                ySpeed = 0.0f;
                yAcc = 0.0f;
                AnimCount = 10.0f;
                Handlung = GEGNER::CRUSHENERHOLEN;

                // Normal cuckolds
                if (AnimPhase == 1)
                    AnimPhase = 0;
                else
                    AnimPhase = 2;
            }
        } break;

        case GEGNER::SCHIESSEN:  // The enemy shoots out of sight
        {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0) {
                // Make your eyes shine
                PartikelSystem.PushPartikel(xPos + 68.0f, yPos + 77.0f, LASERFLAMEPHARAO);
                PartikelSystem.PushPartikel(xPos + 68.0f, yPos + 77.0f, LASERFLAMEPHARAO);
                PartikelSystem.PushPartikel(xPos + 112.0f, yPos + 77.0f, LASERFLAMEPHARAO);
                PartikelSystem.PushPartikel(xPos + 112.0f, yPos + 77.0f, LASERFLAMEPHARAO);

                // Creating shots
                Projectiles.PushProjectile(xPos + 68.0f, yPos + 77.0f, PHARAOLASER, pAim);
                Projectiles.PushProjectile(xPos + 112.0f, yPos + 77.0f, PHARAOLASER, pAim);

                // Play the sound
                SoundManager.PlayWave(50, 128, 22050, SOUND::PHARAODIE);
                SoundManager.PlayWave(70, 128, 11025, SOUND::LASERSHOT);

                // Set the projectile frequency depending on difficulty
                switch (Skill) {
                    case SKILL_EASY:     AnimCount = 10.0f; break;
                    case SKILL_MEDIUM:   AnimCount =  8.5f; break;
                    case SKILL_HARD:     AnimCount =  7.0f; break;
                    case SKILL_HURRICAN: AnimCount =  6.0f; break;
                }

                if (GetRandom(2) == 0) {
                    AnimPhase = 2;
                    Handlung = GEGNER::CRUSHENERHOLEN;
                }
            }
        } break;

        // Pharaoh's head exploded
        case GEGNER::EXPLODIEREN: {
            AnimCount -= Timer.getSpeedFactor();
            Energy = 100.0f;

            // Let's seedle
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);

            // Finished exploding? Then it's completely disassembled.
            if (AnimCount <= 0.0f)
                Energy = 0.0f;
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Pharaoh's head exploded
// --------------------------------------------------------------------------------------

void GegnerPharaoKopf::GegnerExplode() {
    for (int p = 0; p < NUMPLAYERS; p++) {
        if (Player[p].AufPlattform == this)
            Player[p].AufPlattform = nullptr;

        Player[p].PlayFeedback(FFE_BIGRUMBLE);
    }

    // Shards
    for (int i = 0; i < 50; i++) {
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                    yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                    yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                    yPos + static_cast<float>(GetRandom(224)), SMOKEBIG);
    }

    Player[0].Score += 8000;

    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
    SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);

    ShakeAtCenter(4);

    HUD.deactivateBossHUD();

    ScrolltoPlayeAfterBoss();
}
