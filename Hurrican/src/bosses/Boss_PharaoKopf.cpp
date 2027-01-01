// --------------------------------------------------------------------------------------
// Die Pharao-Kopf Endgegner
//
// rammt seitlich gegen die Wände und versucht den Hurri zu zerquetschen
// lässt ggf Steine von der Decke rieseln
// --------------------------------------------------------------------------------------

#include "Boss_PharaoKopf.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Konstruktor
// --------------------------------------------------------------------------------------

GegnerPharaoKopf::GegnerPharaoKopf(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;

    Energy = 6000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    AnimCount = 100.0f;  // Counter für Spezial Aktion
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
// "Bewegungs KI"
// --------------------------------------------------------------------------------------

void GegnerPharaoKopf::DoKI() {
    // Energie anzeigen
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

    //----- Pharao Bewegungs Code

    // Keep Temple's original left edge on screen. The centered widescreen
    // margin would otherwise reveal the blocked approach under the wall.
    // Value1 stays in world coordinates for the head and player collisions.
    const float cameraX = Value1 - (TileEngine.IsTempleLevel ? DirectGraphics.InterfaceLeft() : 0.0f);
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(cameraX, static_cast<float>(Value2));

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Ausfaden und pausieren
    } else if (TileEngine.IsTempleLevel && TileEngine.ScrolltoX != cameraX &&
               (TileEngine.Zustand == TileStateEnum::SCROLLTOLOCK || TileEngine.Zustand == TileStateEnum::LOCKED)) {
        // The output aspect ratio can change in the pause menu.
        TileEngine.ScrolltoX = cameraX;
        if (TileEngine.Zustand == TileStateEnum::LOCKED)
            TileEngine.XOffset = cameraX;
    }

    // Zwischenboss blinkt nicht so lange wie die restlichen Gegner
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(100.0f);  // Rotwerden langsam ausfaden lassen
    else
        DamageTaken = 0.0f;  // oder ganz anhalten

    // Hat der PharaoKopf keine Energie mehr ? Dann explodiert er
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.0f;
        AnimCount = 20.0f;

        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);
        SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAODIE);

        // Endboss-Musik ausfaden und abschalten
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

    // Hälfte der Energie verloren ? Dann Risse Zeigen und kurz Brocken fliegen lassen
    if (Energy < 3000 && AnimPhase < 2) {
        AnimPhase = 2;

        // Brocken
        for (int i = 0; i < 100; i++) {
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);
        }

        SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAORAMM);
        SoundManager.PlayWave(100, 128, 11025, SOUND::PHARAODIE);
    }

    // Je nach Handlung richtig verhalten
    switch (Handlung) {
        case GEGNER::NOTVISIBLE:  // Warten bis der Screen zentriert wurde
        {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Zwischenboss-Musik abspielen, sofern diese noch nicht gespielt wird
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                // Und Boss erscheinen lassen
                Handlung = GEGNER::EINFLIEGEN;

                AnimCount = 1.0f;
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Gegner kommt aus dem Boden raus
        {
            Energy = 6000;
            DamageTaken = 0.0f;

            yPos -= Timer.sync(4.5f);  // Pharao erscheint langsam

            AnimCount -= Timer.sync(1.0f);

            // Boden brodeln lassen wo er auftaucht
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
            if (yPos <= limit)  // Weit genug unten ?
            {
                yPos = limit;
                SoundManager.PlayWave(100, 128, 8000, SOUND::STONEFALL);

                Handlung = GEGNER::LAUFEN;
            }
        } break;

        case GEGNER::LAUFEN:  // In Richtung Spieler rutschen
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

        case GEGNER::CRUSHEN:  // An die Wand klatschen und an der Wand anhalten =)
        {
            // Partikel am Boden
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
                // an die Wand gekommen?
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

                    // Hurri dabei erwischt ?
                    crushSide(true);

                    // Screen Wackeln lassen
                    ShakeAtCenter(3);
                }
            }

            // Rechts an die Wand rutschen ?
            if (xSpeed > 0) {
                pushSide(false);
                // an die Wand gekommen?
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

                    // Hurri dabei erwischt ?
                    crushSide(false);

                    // Screen Wackeln lassen
                    ShakeAtCenter(3);
                }
            }

            // An die Decke gekommen ?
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

                    // Screen Wackeln lassen
                    ShakeAtCenter(3);
                }
            } else

                // An den Boden gekommen ?
                if (ySpeed > 0.0f) {
                // Hurri dabei erwischt ?
                for (int p = 0; p < NUMPLAYERS; p++)
                    if (touchesBody(Player[p]) && Player[p].ypos + Player[p].CollideRect.top > yPos + body.bottom * 0.5f) {
                        Player[p].DamagePlayer(25.0f);

                        // Wieder hoch fliegen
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
                // Screen Wackeln lassen
                ShakeAtCenter(3);
            }
        } break;

        case GEGNER::CRUSHENERHOLEN: {
            // ErholungsCounter runterzählen
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f) {
                int j = GetRandom(3);

                // Schiessen ?
                if (j == 0 && AnimPhase > 1) {
                    Handlung = GEGNER::SCHIESSEN;
                    AnimPhase = 3;
                    AnimCount = 8.0f;
                } else
                    j = GetRandom(2) + 1;

                // Steine von der Decke rieseln lassen ?
                if (j == 1) {
                    // Springen
                    ySpeed = -10.0f;
                    yAcc = 2.0f;

                    // böse kucken
                    if (AnimPhase == 0)
                        AnimPhase = 1;
                    else
                        AnimPhase = 3;

                    Handlung = GEGNER::SPECIAL;
                    TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]);
                }

                // Wieder zerquetschen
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

        case GEGNER::SPECIAL:  // Boss hopft auf und ab und lässt Steine von der Decke rieseln
        {
            if (Unten() && ySpeed > 0.0f) {
                // Stein erscheinen lassen
                Gegner.PushGegner(pAim->xpos, static_cast<float>(Value2), FALLINGROCK, 0, 0, false);

                // Partikel unter Boss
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

                // Normal kucken
                if (AnimPhase == 1)
                    AnimPhase = 0;
                else
                    AnimPhase = 2;
            }
        } break;

        case GEGNER::SCHIESSEN:  // Gegner schiesst aus den Augen
        {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0) {
                // Augen leuchten lassen
                PartikelSystem.PushPartikel(xPos + 68.0f, yPos + 77.0f, LASERFLAMEPHARAO);
                PartikelSystem.PushPartikel(xPos + 68.0f, yPos + 77.0f, LASERFLAMEPHARAO);
                PartikelSystem.PushPartikel(xPos + 112.0f, yPos + 77.0f, LASERFLAMEPHARAO);
                PartikelSystem.PushPartikel(xPos + 112.0f, yPos + 77.0f, LASERFLAMEPHARAO);

                // Schüsse erzeugen
                Projectiles.PushProjectile(xPos + 68.0f, yPos + 77.0f, PHARAOLASER, pAim);
                Projectiles.PushProjectile(xPos + 112.0f, yPos + 77.0f, PHARAOLASER, pAim);

                // Sound ausgeben
                SoundManager.PlayWave(50, 128, 22050, SOUND::PHARAODIE);
                SoundManager.PlayWave(70, 128, 11025, SOUND::LASERSHOT);

                // Je nach SchwierigkeitsGrad die Schuss Frequenz setzen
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

        // Pharao Kopf explodiert
        case GEGNER::EXPLODIEREN: {
            AnimCount -= Timer.getSpeedFactor();
            Energy = 100.0f;

            // brodeln lassen
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTER);
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(224)),
                                        yPos + static_cast<float>(GetRandom(224)), ROCKSPLITTERSMALL);

            // Fertig explodiert ? Dann wird er ganz zerlegt
            if (AnimCount <= 0.0f)
                Energy = 0.0f;
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// PharaoKopf explodiert
// --------------------------------------------------------------------------------------

void GegnerPharaoKopf::GegnerExplode() {
    for (int p = 0; p < NUMPLAYERS; p++) {
        if (Player[p].AufPlattform == this)
            Player[p].AufPlattform = nullptr;

        Player[p].PlayFeedback(FFE_BIGRUMBLE);
    }

    // Splitter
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
