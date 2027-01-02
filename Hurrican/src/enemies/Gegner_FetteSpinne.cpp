// --------------------------------------------------------------------------------------
// The large Spider
//
// Crawling towards the Hurrican and ballooning lasers
// --------------------------------------------------------------------------------------

#include "Gegner_FetteSpinne.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFetteSpinne::GegnerFetteSpinne(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 180;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimStart = 0;
    AnimEnde = 9;
    AnimSpeed = 0.5f;
    ChangeLight = Light;
    Destroyable = true;
    ShotDelay = 10.0f;
    WalkState = 0;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerFetteSpinne::DoDraw() {

    // Normal or on the head?
    bool v = (WalkState != 0);

    bool h = (BlickRichtung == DirectionEnum::RECHTS);

    pGegnerGrafix[GegnerArt]->itsRect = pGegnerGrafix[GegnerArt]->itsPreCalcedRects[AnimPhase];
    pGegnerGrafix[GegnerArt]->RenderMirroredSprite(xPos - TileEngine.XOffset,
                                                   yPos - TileEngine.YOffset, 0xFFFFFFFF, h, v);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFetteSpinne::DoKI() {
    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;  // Reset the counter
            AnimPhase++;    // Advance to the next animation frame

            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        }
    }  // Animate

    // Turn around when the player shoots from behind
    //
    if (DamageTaken > 0.0f) {
        if (pAim->xpos + 40.0f < xPos + 70.0f)
            BlickRichtung = DirectionEnum::LINKS;
        else
            BlickRichtung = DirectionEnum::RECHTS;
    }

    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::LAUFEN: {
            // Setting the speed
            xAcc = 5.0f * Direction::asInt(BlickRichtung);

            xSpeed = std::clamp(xSpeed, -12.0f, 12.0f);

            // Turning around on walls
            //
            if ((xSpeed < 0.0f && (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)) ||
                (xSpeed > 0.0f && (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND)))
                BlickRichtung = Direction::invert(BlickRichtung);

            // Then check : Player shoots at the spider?
            if (WalkState == 0)
                if (((pAim->xpos + 35.0f < xPos + 50.0f &&
                    pAim->Blickrichtung == DirectionEnum::RECHTS && BlickRichtung == DirectionEnum::LINKS) ||
                    (pAim->xpos + 35.0f >= xPos + 50.0f &&
                    pAim->Blickrichtung == DirectionEnum::LINKS && BlickRichtung == DirectionEnum::RECHTS)) &&
                    pAim->Aktion[AKTION_SHOOT]) {
                    // Looking for a blanket over the spider
                    bool block = false;
                    int a = 0;
                    uint32_t b =
                        TileEngine.TileAt(static_cast<int>(xPos / TILESIZE_X),
                                          static_cast<int>(yPos / TILESIZE_Y) + a)
                            .Block;

                    while (a < 10 && block == false) {
                        b = TileEngine
                                .TileAt(static_cast<int>(xPos / TILESIZE_X),
                                        static_cast<int>(yPos / TILESIZE_Y) + a)
                                .Block;

                        // Ceiling found?
                        if (b & BLOCKWERT_WAND)
                            block = true;

                        a++;
                    }

                    // Ceiling over it? Then jump up
                    if (block == true) {
                        Handlung = GEGNER::SPECIAL;
                        AnimPhase = 20;
                        AnimEnde = 0;
                        AnimSpeed = 0.0f;
                        AnimCount = 2.0f;
                        xSpeed = 0.0f;
                        xAcc = 0.0f;
                    }
                }

            // Then drop on the player.
            if (WalkState == 1) {
                if (yPos < pAim->ypos && PlayerAbstandHoriz() < 20) {
                    Handlung = GEGNER::SPECIAL;
                    AnimPhase = 20;
                    AnimEnde = 0;
                    AnimSpeed = 0.0f;
                    AnimCount = 0.0f;
                    xSpeed = 0.0f;
                    xAcc = 0.0f;
                }
            }

            // Too far away from the player?
            if (xPos + 50.0f < pAim->xpos + 35.0f - 200.0f)
                BlickRichtung = DirectionEnum::RECHTS;
            if (xPos + 50.0f > pAim->xpos + 35.0f + 200.0f)
                BlickRichtung = DirectionEnum::LINKS;

        } break;

        // Go into the squat for a short time
        case GEGNER::SPECIAL: {
            AnimCount -= Timer.sync(1.0f);

            // Jumping off
            if (AnimCount < 0.0f) {
                Handlung = GEGNER::SPRINGEN;
                AnimPhase = 10;
                AnimEnde = 19;
                AnimSpeed = 0.5f;
                AnimStart = 19;

                if (WalkState == 0)
                    ySpeed = -25.0f;
                else {
                    ySpeed = 20.0f;
                    yAcc = 2.0f;
                }
            }
        } break;

        // Turning in flight
        case GEGNER::SPRINGEN: {
            // Arriving at the ceiling or on the floor?
            if ((ySpeed < 0.0f && blocko & BLOCKWERT_WAND) || (ySpeed > 0.0f && blocku & BLOCKWERT_WAND) ||
                (ySpeed > 0.0f && blocku & BLOCKWERT_PLATTFORM)) {
                AnimPhase = 0;
                AnimStart = 0;
                AnimEnde = 9;
                AnimSpeed = 0.5f;

                ySpeed = 0.0f;
                yAcc = 0.0f;

                Handlung = GEGNER::LAUFEN;

                // Reversing
                if (WalkState == 0)
                    WalkState = 1;
                else
                    WalkState = 0;
            }

        } break;

        default:
            break;

    }  // switch
}

// --------------------------------------------------------------------------------------
// large spider exploded
// --------------------------------------------------------------------------------------

void GegnerFetteSpinne::GegnerExplode() {
    for (int i = 0; i < 15; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(170)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(72)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 4; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(100)),
                                    yPos + static_cast<float>(GetRandom(30)), SPLITTER);

    for (int i = 0; i < 16; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(100)),
                                    yPos + static_cast<float>(GetRandom(30)), SPIDERSPLITTER);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION3);

    Player[0].Score += 800;  // Award points
}
