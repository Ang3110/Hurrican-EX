// --------------------------------------------------------------------------------------
// The nasty Bratklops
//
// comes in from the side and pukes maggots shoots green laser every now and then
// --------------------------------------------------------------------------------------

#include "Boss_Bratklops.hpp"
#include "stdafx.hpp"

// DKS - Note: I am not sure if this boss ever actually made it into the final game.
//      I recall encountering it on my test play-throughs. Perhaps this is the reason
//      the bratklopslaser.png sprite below had unusual dimensions compared to its
//      on-disk dimensions (16x16 vs. 30x60 on-disk). Furthermore, bratklopsshot had
//      two frames in its sprite in code, but on-disk only one frame. Even further,
//      in opponent_Helper.cpp, bratklops0000.png is loaded wi.hpp 323x400 dimensions
//      but its on-disk dimensions are 232x400. All in all, I think this points to
//      the entire Bratklops enemy being a candidate for removal from the game (TODO).

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerBratklops::GegnerBratklops(int Wert1, int Wert2, bool Light) :
    ShotDelay(0.0f),
    ActionDelay(0.0f),
    FlareDelay(0.0f)
{
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 8000;
    ChangeLight = Light;
    Destroyable = true;
    AnimPhase = 0;
    AnimStart = 0;
    AnimEnde = 10;
    AnimCount = 0.0f;
    AnimSpeed = 1.0f;
    Value1 = Wert1;
    Value2 = Wert2;
    TestBlock = false;
    OwnDraw = true;

    // Load additional sprites
    //
    for (int i = 0; i < 6; i++)
        pGfx[i] = new DirectGraphicsSprite();

    pLaser = new DirectGraphicsSprite();
    pFlare = new DirectGraphicsSprite();

    pGfx[0]->LoadImage("bratklops0000.png", 232, 400, 232, 400, 1, 1);
    pGfx[1]->LoadImage("bratklops0001.png", 232, 400, 232, 400, 1, 1);
    pGfx[2]->LoadImage("bratklops0002.png", 232, 400, 232, 400, 1, 1);
    pGfx[3]->LoadImage("bratklops0003.png", 232, 400, 232, 400, 1, 1);
    pGfx[4]->LoadImage("bratklops0004.png", 232, 400, 232, 400, 1, 1);
    pGfx[5]->LoadImage("bratklops0005.png", 232, 400, 232, 400, 1, 1);

    // DKS - Corrected dimensions from 16x16 to 30x60, to match actual image file.
    //      Also see my notes in comments at top of this file.
    pLaser->LoadImage("bratklopslaser.png", 16, 16, 16, 16, 1, 1);
    pFlare->LoadImage("bratklopsshot2.png", 180, 180, 180, 180, 1, 1);

    pFlare->SetRect(0, 0, 180, 180);
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerBratklops::DoDraw() {
    // Render enemies
    // Animation exists only from 1-5, after which it runs backwards
    //

    int a = AnimPhase;
    if (a > 5)
        a = 10 - a;

    pGfx[a]->RenderSprite(xPos - TileEngine.XOffset,
                          yPos - TileEngine.YOffset, 0xFFFFFFFF);

    // Laser rendering?
    //
    if (FlareDelay > 0.0f) {
        int c;

        if (FlareDelay > 544.0f)
            c = static_cast<int>(128.0f - (FlareDelay - 544.0f) / 2.0f);
        else {
            c = static_cast<int>(FlareDelay);

            if (c > 128)
                c = 128;
        }

        DirectGraphics.SetAdditiveMode();
        D3DCOLOR Color = D3DCOLOR_RGBA(255, 255, 255, c);
        pFlare->RenderSpriteRotated(xPos - TileEngine.XOffset + 64.0f,
                                    yPos - TileEngine.YOffset + 122.0f,
                                    FlareDelay * 2.0f, Color);
        pFlare->RenderSpriteRotated(xPos - TileEngine.XOffset + 64.0f,
                                    yPos - TileEngine.YOffset + 122.0f,
                                    FlareDelay * 2.0f, Color);

        // Laser rendering
        //
        if (FlareDelay > 150.0f &&
            ((Handlung == GEGNER::SPECIAL && static_cast<int>(FlareDelay) % 90 < 60) || Handlung == GEGNER::SPECIAL3)) {
            // DKS - Added function WaveIsPlaying() to SoundManagerClass:
            if (!SoundManager.WaveIsPlaying(SOUND::BRATLASER))
                SoundManager.PlayWave(100, 128, 11025, SOUND::BRATLASER);

            VERTEX2D TriangleStrip[4];  // Strip for a Sprite
            int Winkel = static_cast<int>((FlareDelay - 128.0f) / 4.5f) - 20;

            while (Winkel < 0)
                Winkel += 360;

            // Vertex coordinates
            float l = xPos - TileEngine.XOffset + 140.0f - 0.5f;  // Left
            float o = yPos - TileEngine.YOffset + 215.0f - 0.5f;  // Top
            float r = xPos - TileEngine.XOffset + 170.0f + 0.5f;  // Right
            float u = yPos - TileEngine.YOffset + 800.0f + 0.5f;  // Bottom

            // Texture coordinates
            float tl = 0.0f;
            float tr = 1.0f;
            float to = 0.0f;
            float tu = 1.0f;

            TriangleStrip[0].color = TriangleStrip[1].color = TriangleStrip[2].color = TriangleStrip[3].color =
                0xFFFFFFFF;
            TriangleStrip[0].x = l;
            TriangleStrip[0].y = o;
            TriangleStrip[0].tu = tl;
            TriangleStrip[0].tv = to;
            TriangleStrip[1].x = r;
            TriangleStrip[1].y = o;
            TriangleStrip[1].tu = tr;
            TriangleStrip[1].tv = to;
            TriangleStrip[2].x = l;
            TriangleStrip[2].y = u;
            TriangleStrip[2].tu = tl;
            TriangleStrip[2].tv = tu;
            TriangleStrip[3].x = r;
            TriangleStrip[3].y = u;
            TriangleStrip[3].tu = tr;
            TriangleStrip[3].tv = tu;

            // Setting up texture
            DirectGraphics.SetTexture(pLaser->itsTexIdx);

            // Rotate flashes
            glm::mat4x4 matTrans, matTrans2;

            glm::mat4x4 matRot = glm::rotate(glm::mat4x4(1.0f), DegreetoRad[360 - Winkel], glm::vec3(0.0f, 0.0f, 1.0f));  // Rotation matrix
            D3DXMatrixTranslation(&matTrans, -l - 15, -o, 0.0f);      // Translate to the origin
            D3DXMatrixTranslation(&matTrans2, l + 15, o, 0.0f);       // Undo the transform
            /*glm::mat4x4*/ matWorld = matRot * matTrans;        // Displacement and rotation
            matWorld = matTrans2 * matWorld;     // and back again
            g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
            load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif

            DirectGraphics.SetFilterMode(true);

            // Drawing flashes
            //
            DirectGraphics.RendertoBuffer(GL_TRIANGLE_STRIP, 2, &TriangleStrip[0]);

            DirectGraphics.SetFilterMode(false);

            // Restore the projection matrix
            //
            matWorld = glm::mat4x4(1.0f);
            g_matModelView = matWorld * g_matView;
#if defined(GL1)
            load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif

            DirectGraphics.SetColorKeyMode();

            // Collision query with players through rotated rectangles (as in the player flash)
            //
            RECT_struct Rect;  // rectangle for collision detection
            // A laser piece is roughly
            Rect.left = 0;  // A 24x24 rectangle estimated
            Rect.top = 0;
            Rect.right = 24;
            Rect.bottom = 24;

            float xstart = xPos + 145.0f;
            float ystart = yPos + 203.0f;

            // Rotate rectangles for collision interrogation
            for (int i = 0; i < 25; i++) {
            // To show the rects that are checked
#ifndef NDEBUG
                if (DebugMode == true)
                    RenderRect(xstart - TileEngine.XOffset, ystart - TileEngine.YOffset, 24, 24,
                               0x80FFFFFF);
#endif  //NDEBUG

                // Check laser for collision with player
                //

                float xs = xstart;
                float ys = ystart;

                for (int j = 0; j < NUMPLAYERS; j++)
                    if (SpriteCollision(Player[j].xpos, Player[j].ypos, Player[j].CollideRect, xs, ys, Rect) == true) {
                        Player[j].DamagePlayer(Timer.sync(10.0f));
                    }

                // And the next rectangle
                //
                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // xstart += static_cast<float>(24*cos(PI * (360 - Winkel + 90) / 180));
                // ystart += static_cast<float>(24*sin(PI * (360 - Winkel + 90) / 180));
                xstart += 24.0f * cos_deg(360 - Winkel + 90);
                ystart += 24.0f * sin_deg(360 - Winkel + 90);

                if (TileEngine.BlockUnten(xs, ys, xs, ys, Rect) & BLOCKWERT_WAND) {
                    // Sparks and smoke on the ground
                    //
                    if (GetRandom(2) == 0)
                        PartikelSystem.PushPartikel(xs + static_cast<float>(GetRandom(24)),
                                                    ys + static_cast<float>(GetRandom(24)), FUNKE2);
                    if (GetRandom(2) == 0)
                        PartikelSystem.PushPartikel(xs - 15.0f + static_cast<float>(GetRandom(24)),
                                                    ys - 40.0f + static_cast<float>(GetRandom(8)), SMOKE2);
                }
            }
        } else
            SoundManager.StopWave(SOUND::BRATLASER);

        if (FlareDelay > 800.0f) {
            FlareDelay = 0.0f;
            Handlung = GEGNER::STEHEN;
        }
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerBratklops::DoKI() {
    //glm::mat4x4 swap;

    /*// TODO
    static float c = 480.0f;
    static float d = 40.0f;

    c += Timer.sync(d);
    if ((d > 0.0f && c > 480.0f)||
        (d < 0.0f && c < 0.0f))
        d *= -1.0f;

    D3DXMatrixOrthoOffCenterLH(&swap, 0, RENDERWIDTH, c, 480 - c, 0.0f, 1.0f);
    lpD3DDevice->SetTransform(D3DTS_PROJECTION, &swap); */

    // Faster waddling
    //
    AnimSpeed = Energy / 8000.0f * 1.8f;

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

    // Draw the health bar
    if (Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(8000, Energy);

    // Activate the boss and start the music
    //
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollLevel(static_cast<float>(Value1), static_cast<float>(Value2),
                               TileStateEnum::SCROLLTOLOCK);  // Center the camera on the boss
        xPos -= 232;                                   // and put boss out of the screen

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(50.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Trigger the explosion when the boss runs out of health
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        FlareDelay = 0.0f;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::NOTVISIBLE:  // Wait for the camera to center on the arena
        {
            // xPos = Value1 - 232;

            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                //
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS)) {
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                    // Bring the boss into view
                    //
                    Handlung = GEGNER::EINFLIEGEN;
                }
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Fly into view
        {
            Energy = 8000;
            DamageTaken = 0.0f;

            xPos += Timer.sync(4.0f);

            if (xPos > Value1) {
                xPos = static_cast<float>(Value1);
                Handlung = GEGNER::STEHEN;
            }
        } break;

        case GEGNER::STEHEN: {
            static int oldaction = 0;

            // Waiting for next action
            //
            ActionDelay -= Timer.sync(1.0f);
            if (ActionDelay <= 0.0f) {
                int j;

                // No action double
                //
                do {
                    j = GetRandom(6);
                } while (j == oldaction);

                oldaction = j;

                // Ballers
                //
                switch (j) {
                    case 0: {
                        Handlung = GEGNER::BOMBARDIEREN;
                        ActionDelay = 8.0f;
                        Projectiles.PushProjectile(xPos + 146.0f, yPos + 186.0f, BRATKLOPSSHOT);
                        SoundManager.PlayWave(100, 128, 8000, SOUND::GRANATE);
                        Shots = GetRandom(3) + 3;
                    } break;
                    // Pukes
                    //
                    case 1: {
                        Handlung = GEGNER::SCHIESSEN;
                        ShotDelay = 1.0f;
                        SoundManager.PlayWave(100, 128, 11025, SOUND::KOTZEN);
                    } break;
                    // Lasers
                    //
                    case 2: {
                        Handlung = GEGNER::SPECIAL;
                        FlareDelay = 0.0f;
                        SoundManager.PlayWave(100, 128, 8000, SOUND::SPIDERSCREAM);
                    } break;
                    // large bollards
                    //
                    case 3: {
                        Handlung = GEGNER::SPECIAL2;
                        FlareDelay = 0.0f;
                        SoundManager.PlayWave(100, 128, 8000, SOUND::SPIDERSCREAM);
                    } break;
                    // Laser from right to left
                    //
                    case 4: {
                        Handlung = GEGNER::SPECIAL3;
                        FlareDelay = 800.0f;
                        SoundManager.PlayWave(100, 128, 8000, SOUND::SPIDERSCREAM);
                    } break;
                    // Pause
                    //
                    case 5: {
                        ActionDelay = 16.0f;
                    } break;
                }
            }
        } break;

        // Enemy balloons green snotbolts
        //
        case GEGNER::BOMBARDIEREN: {
            ActionDelay -= Timer.sync(1.0f);

            if (ActionDelay <= 0.0f) {
                ActionDelay = 8.0f;
                Projectiles.PushProjectile(xPos + 146.0f, yPos + 186.0f, BRATKLOPSSHOT);
                SoundManager.PlayWave(100, 128, 8000, SOUND::GRANATE);
                Shots--;
                if (Shots == 0)
                    Handlung = GEGNER::STEHEN;
            }
        } break;

        // Shooting laser that wanders along the ground (from left to right)
        //
        case GEGNER::SPECIAL: {
            FlareDelay += Timer.sync((10000.0f - Energy) / 1000.0f);
        } break;

        // Shooting laser that wanders along the ground (from right to left)
        //
        case GEGNER::SPECIAL3: {
            FlareDelay -= Timer.sync((10000.0f - Energy) / 750.0f);
            if (FlareDelay < 210.0f) {
                FlareDelay = 0.0f;
                Handlung = GEGNER::STEHEN;
                ActionDelay = 8.0f;
            }
        } break;

        // Laser charge and then shoot three large Bollers
        //
        case GEGNER::SPECIAL2: {
            FlareDelay += Timer.sync((10000.0f - Energy) / 1000.0f);
            if (FlareDelay > 255.0f) {
                FlareDelay = 0.0f;
                Handlung = GEGNER::STEHEN;
                ActionDelay = 8.0f;

                Projectiles.PushProjectile(xPos + 60.0f, yPos + 50.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 84.0f, yPos + 80.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 108.0f, yPos + 115.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 130.0f, yPos + 150.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 145.0f, yPos + 185.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 130.0f, yPos + 220.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 108.0f, yPos + 255.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 84.0f, yPos + 290.0f, BRATKLOPSSHOT);
                Projectiles.PushProjectile(xPos + 60.0f, yPos + 320.0f, BRATKLOPSSHOT);

                SoundManager.PlayWave(100, 128, 8000, SOUND::GRANATE);
                SoundManager.PlayWave(100, 128, 11025, SOUND::GRANATE);
                SoundManager.PlayWave(100, 128, 11025, SOUND::BRATLASER);
            }
        } break;

        case GEGNER::EXPLODIEREN: {
            Energy = 100.0f;

            // Explode
            //
            if (GetRandom(5) == 0)
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180)),
                                            yPos + static_cast<float>(GetRandom(500)), EXPLOSION_GREEN);
            if (GetRandom(3) == 0)
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(150)),
                                            yPos + 100.0f + static_cast<float>(GetRandom(200)) , MADEBLUT);
            if (GetRandom(8) == 0)
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

            xPos -= Timer.sync(3.0f);

            // Finished exploding? Then the spacko is completely disassembled
            //
            if (xPos - TileEngine.XOffset <= -300)
                Energy = 0.0f;
        } break;

        case GEGNER::SCHIESSEN: {
            // Action over?
            //
            // DKS - Added function WaveIsPlaying() to SoundManagerClass:
            // if (SoundManager.its_Sounds [SOUND::KOTZEN]->isPlaying == false)
            if (!SoundManager.WaveIsPlaying(SOUND::KOTZEN)) {
                ActionDelay = 10.0f;
                Handlung = GEGNER::STEHEN;
            }

            // Made pukes
            //
            ShotDelay -= Timer.sync(1.0f);
            if (ShotDelay <= 0.0f) {
                if (Skill == SKILL_EASY)
                    ShotDelay = 0.40f;
                else if (Skill == SKILL_MEDIUM)
                    ShotDelay = 0.30f;
                else
                    ShotDelay = 0.20f;

                Gegner.PushGegner(xPos + 121.0f + static_cast<float>(GetRandom(6)),
                                  yPos + 105.0f + static_cast<float>(GetRandom(6)), MADE, 0, 0, false);
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player touched the Bratklops for this we take another rect because the normal enemy
    // rect is only the green eye where you can hit the enemy
    //
    // RECT_struct rect;

    // rect.top    = 100;
    // rect.left   = 0;
    // rect.bottom = 340;
    // rect.right  = 60;

    TestDamagePlayers(Timer.sync(4.0f));

    // rect.top    = 100;
    // rect.left   = 0;
    // rect.bottom = 300;
    // rect.right  = 120;

    TestDamagePlayers(Timer.sync(4.0f));
}

// --------------------------------------------------------------------------------------
// Braktklops exploded
// --------------------------------------------------------------------------------------

void GegnerBratklops::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);

    // Release additional graphics
    //
    for (int i = 0; i < 6; i++)
        delete (pGfx[i]);

    delete (pLaser);
    delete (pFlare);

    ScrolltoPlayeAfterBoss();
}
