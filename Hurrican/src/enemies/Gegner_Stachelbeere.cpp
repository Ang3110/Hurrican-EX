// --------------------------------------------------------------------------------------
// Gooseberry
//
// Rolls through the cave and sometimes works up to ball =
// --------------------------------------------------------------------------------------

#include "Gegner_Stachelbeere.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerStachelbeere::GegnerStachelbeere(int Wert1, int Wert2, bool Light) :
    RollCount(0.0f)
{
    Handlung = GEGNER::LAUFEN;
    Energy = 120;
    BlickRichtung = DirectionEnum::LINKS;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimSpeed = 0.3f;
    AnimStart = 0;
    AnimEnde = 5;
    ChangeLight = Light;
    Destroyable = false;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Own Drawroutine
// --------------------------------------------------------------------------------------

void GegnerStachelbeere::DoDraw() {

    D3DCOLOR color = 0xFFFFFFFF;

    bool mirrored = (BlickRichtung == DirectionEnum::RECHTS);

    switch (Handlung) {
        case GEGNER::LAUFEN:
        case GEGNER::LAUFEN2: {
            pGegnerGrafix[GegnerArt]->SetRect(AnimPhase * 60, 0, (AnimPhase + 1) * 60, 60);
            pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                                   yPos - TileEngine.YOffset, AnimPhase, color,
                                                   mirrored);

        } break;

        case GEGNER::OEFFNEN:
        case GEGNER::SCHLIESSEN:
        case GEGNER::SCHIESSEN: {
            pGegnerGrafix[GegnerArt]->SetRect((AnimPhase % 3) * 120, (AnimPhase / 3 + 1) * 60,
                                              (AnimPhase % 3) * 120 + 120, (AnimPhase / 3 + 2) * 60);

            if (!mirrored)
                pGegnerGrafix[GegnerArt]->RenderMirroredSprite(xPos - TileEngine.XOffset - 60.0f,
                                                               yPos - TileEngine.YOffset, color);
            else
                pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                                       yPos - TileEngine.YOffset, color);
        } break;
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerStachelbeere::DoKI() {
    // Falling down?
    if (!(blocku & (BLOCKWERT_WAND | BLOCKWERT_PLATTFORM | BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R)))
        yAcc = 8.0f;

    // AnimSpeed to match the speed of movement
    if (Handlung == GEGNER::LAUFEN || Handlung == GEGNER::LAUFEN2) {

        float temp = xSpeed;
        if (temp < 0.0f)
            temp *= -1;

        AnimSpeed = 2.8f - temp / 4.0f;
    }

    if (ySpeed > 0.0f) {
        if (ySpeed > 40.0f)
            ySpeed = 40.0f;

        // Taking off on the ground?
        if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
            // Particles are produced
            // int i = 0;
            for (int i = 0; i < 10; i++)
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(60)),
                                            yPos + 50.0f, FUNKE);

            for (int i = 0; i < 5; i++)
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(40)),
                                            yPos + 40.0f, SMOKE);

            // Reversing speed
            ySpeed *= -0.5f;

            if (ySpeed > -5.0f) {
                ySpeed = 0.0f;
                yAcc = 0.0f;
            }
        }
    }

    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::OEFFNEN:  // Ball opens
        {
            SimpleAnimation();

            if (AnimPhase >= AnimEnde - 1) {
                ShotCount = 4;
                RollCount = 4.0f;

                Handlung = GEGNER::SCHIESSEN;
                AnimStart = -1;
                AnimPhase = AnimEnde - 2;
            }
        } break;

        case GEGNER::SCHIESSEN:  // Ball ball
        {
            RollCount -= Timer.sync(1.0f);

            if (RollCount < 0.0f) {
                int off = 25;

                if (BlickRichtung == DirectionEnum::LINKS)
                    off = -60;

                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::GRANATE);

                Gegner.PushGegner(xPos + static_cast<float>(ShotCount * 15 + off),
                                  yPos + 10.0f, MINIROCKET, 0, 99, false, false);

                RollCount = 2.0f;
                ShotCount--;

                if (ShotCount <= 0) {
                    Handlung = GEGNER::SCHLIESSEN;
                }
            }
        } break;

        case GEGNER::SCHLIESSEN:  // The ball closes again
        {
            SimpleAnimation(true);

            if (AnimPhase <= AnimStart + 1) {
                AnimStart = 0;
                AnimEnde = 5;
                Handlung = GEGNER::LAUFEN;
                RollCount = 50.0f;
                Destroyable = false;
            }
        } break;

        // Braking
        case GEGNER::LAUFEN2: {
            SimpleAnimation();
            bool stop = false;

            // Braking
            if (xSpeed > 0.0f) {
                xSpeed -= Timer.sync(1.0f);

                if (xSpeed < 0.0f)
                    stop = true;
            } else if (xSpeed < 0.0f) {
                xSpeed += Timer.sync(1.0f);

                if (xSpeed > 0.0f)
                    stop = true;
            } else
                stop = true;

            // Stopped?
            if (stop) {
                xSpeed = 0.0f;
                Handlung = GEGNER::OEFFNEN;
                Destroyable = true;
                AnimPhase = 0;
                AnimEnde = 16;
                AnimSpeed = 1.0f;
                SoundManager.PlayWave(50, 128, 12000 + SDL_rand(1000), SOUND::STEAM);
            }
        } break;

        case GEGNER::LAUFEN:  // Ball bouncing along the corridor
        {
            if (RollCount > 0.0f)
                RollCount -= Timer.sync(1.0f);

            SimpleAnimation();

            if (BlickRichtung == DirectionEnum::LINKS)
                xAcc = -10.0f;
            else
                xAcc = 10.0f;

            xSpeed = std::clamp(xSpeed, -10.0f, 10.0f);

            // Turn around on the wall or at the edge of the screen when the screen is curled
            const auto arena = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, TileEngine.HasWideBossArena());
            if ((TileEngine.Zustand == TileStateEnum::LOCKED && BlickRichtung == DirectionEnum::LINKS && xPos < arena.left) ||

                (TileEngine.Zustand == TileStateEnum::LOCKED && BlickRichtung == DirectionEnum::RECHTS &&
                 xPos > arena.right - 50) ||

                (BlickRichtung == DirectionEnum::LINKS && (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)) ||

                (BlickRichtung == DirectionEnum::RECHTS && (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND))) {
                xSpeed *= -1;
                BlickRichtung = Direction::invert(BlickRichtung);
            }

            if (ySpeed == 0.0f && RollCount <= 0.0f && (blocku & BLOCKWERT_WAND) && PlayerAbstand() < 400) {
                Handlung = GEGNER::LAUFEN2;
                xAcc = 0.0f;
            }

        } break;

        default:
            break;
    }  // switch

    // Does the ball touch the player?
    //
    Wegschieben(GegnerRect[GegnerArt], 4.0f);
}

// --------------------------------------------------------------------------------------
// Spiked ball explosion
// --------------------------------------------------------------------------------------

void GegnerStachelbeere::GegnerExplode() {
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(60)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(60)), EXPLOSION_MEDIUM2);

    // Explosion
    PartikelSystem.PushPartikel(xPos - 15.0f,
                                yPos - 15.0f, EXPLOSION_BIG);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION4);  // Play the sound

    Player[0].Score += 300;

    // Spawning a few more rockets
    Gegner.PushGegner(xPos + 15.0f, yPos + 35.0f, MINIROCKET, 0, 99, false, false);

    Gegner.PushGegner(xPos + 45.0f, yPos + 35.0f, MINIROCKET, 0, 99, false, false);

    Gegner.PushGegner(xPos + 30.0f, yPos + 20, MINIROCKET, 0, 99, false, false);
}
