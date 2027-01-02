// --------------------------------------------------------------------------------------
// The Punisher
//
// Appears when the time has expired.
// The Punisher is constantly chasing the player, but rather slowly.
// He is almost invincible, and when touched the player loses a life and all
// Weapons Powerups, but gets full time for it again
// If the player defeats the Punisher, he gets an extra life, full of time and masses of extras (I still
// have to think of which ones)
// --------------------------------------------------------------------------------------

#include "Gegner_Punisher.hpp"
#include "HUD.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPunisher::GegnerPunisher(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    Energy = 20000;

    ChangeLight = Light;
    Destroyable = false;
    Value1 = Wert1;
    Value2 = Wert2;
    OwnDraw = true;
    TestBlock = false;
    Active = true;
    alpha = 0.0f;
    ShotDelay = 0.0f;

    AnimPhase = 15;
    AnimCount = 15.0f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerPunisher::DoDraw() {
    // render differently depending on the action
    //
    switch (Handlung) {
        // rendering in wandering strips
        case GEGNER::INIT2:
        case GEGNER::SPECIAL: {
            for (int i = 0; i < 170; i++) {
                pGegnerGrafix[GegnerArt]->SetRect(3 * 170, 2 * 170 + i, 4 * 170, 2 * 170 + i + 1);
                pGegnerGrafix[GegnerArt]->RenderSprite(
                        xPos - TileEngine.XOffset +
                        static_cast<float>(sin((alpha / 20.0f) + i / 10.0f) * ((255.0f - alpha) / 255.0f * 200.0f)),
                    yPos - TileEngine.YOffset + static_cast<float>(i),
                    D3DCOLOR_RGBA(255, 255, 255, static_cast<int>(alpha)));
            }
        } break;

        // Normal rendering
        case GEGNER::LAUFEN: {
            pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                                   yPos - TileEngine.YOffset, AnimPhase,
                                                   D3DCOLOR_RGBA(255, 255, 255, 255));
        } break;
    }
}

// --------------------------------------------------------------------------------------
// Follow the player
// --------------------------------------------------------------------------------------

void GegnerPunisher::FollowPlayer() {
    if (xPos + 50 < pAim->xpos + 35)
        xAcc = 2.0f;
    if (xPos + 50 > pAim->xpos + 35)
        xAcc = -2.0f;

    if (yPos + 100 < pAim->ypos + 40)
        yAcc = 2.0f;
    if (yPos + 100 > pAim->ypos + 40)
        yAcc = -2.0f;

    xSpeed = std::clamp(xSpeed, -15.0f, 15.0f);
    ySpeed = std::clamp(ySpeed, -15.0f, 15.0f);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPunisher::DoKI() {
    // Split-screen targeting may have selected a partner who still has time.
    if (Handlung != GEGNER::SPECIAL && !pAim->TimedOut()) {
        for (int p = 0; p < NUMPLAYERS; ++p)
            if (Player[p].TimedOut())
                pAim = &Player[p];
        if (!pAim->TimedOut())
            Vanish();
    }

    switch (Handlung) {
        // Initialize
        case GEGNER::INIT: {
            // Centering
            xPos = static_cast<float>(TileEngine.XOffset + 320.0f - 100.0f / 2.0f);
            yPos = static_cast<float>(TileEngine.YOffset + 240.0f - 95.0f / 2.0f);

            alpha = 0.0f;
            Handlung = GEGNER::INIT2;

            SoundManager.StopSong(MUSIC::STAGEMUSIC, true);

            // DKS - Punisher music is now loaded on-demand:
            SoundManager.LoadSong("Punisher.it", MUSIC::PUNISHER);

            SoundManager.PlaySong(MUSIC::PUNISHER, false);

        } break;

        // Fade in
        case GEGNER::INIT2: {
            // Fade in
            alpha += Timer.sync(5.0f);

            if (alpha > 255.0f) {
                alpha = 255.0f;
                Handlung = GEGNER::LAUFEN;
                Destroyable = true;
            }

        } break;

        // Follow the player
        case GEGNER::LAUFEN: {
            // Follow the player
            FollowPlayer();

            // Test whether the player has touched the Punisher
            bool caught = false;
            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].TimedOut() &&
                    SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[p].xpos, Player[p].ypos,
                                    Player[p].CollideRect) == true) {
                    // The player dies
                    Player[p].Energy = 0.0f;

                    // and loses weapons
                    for (int i = 0; i < 4; i++)
                        if (Player[p].CurrentWeaponLevel[i] > 1)
                            Player[p].CurrentWeaponLevel[i]--;

                    caught = true;
                }
            // Check both collisions before resetting any expired clock.
            if (caught) {
                for (int p = 0; p < NUMPLAYERS; ++p)
                    if (Player[p].TimedOut())
                        Player[p].TimeRemaining = TileEngine.InitialTime();
                Energy = 0.0f;
            }

            // Setting the animation phase
            if (xAcc < 0.0f) {
                if (AnimCount > 20.0f)
                    AnimCount = 20.0f;
                AnimCount -= Timer.sync(1.0f);
                if (AnimCount < 0.0f)
                    AnimCount = 10.0f;
            } else {
                if (AnimCount < 10.0f)
                    AnimCount = 10.0f;
                AnimCount += Timer.sync(1.0f);
                if (AnimCount > 30.0f)
                    AnimCount = 20.0f;
            }

            AnimPhase = static_cast<int>(AnimCount);
        } break;

        // Fade out
        case GEGNER::SPECIAL: {
            xAcc = 0.0f;
            yAcc = 0.0f;
            xSpeed = 0.0f;
            ySpeed = 0.0f;

            // Fade out
            alpha -= Timer.sync(5.0f);

            if (alpha < 0.0f) {
                alpha = 0.0f;
                Energy = 0.0f;
            }

        } break;

        default:
            break;
    }  // switch

    // Boss or SummaryScreen? then disappear
    if (HUD.isBossHUDActive() || ShowSummary == true)
        Energy = 0.0f;

    if (Energy <= 0.0f && alpha > 0.0f && Handlung != GEGNER::SPECIAL)
        Vanish();
}

// --------------------------------------------------------------------------------------
// Punisher is disappearing
// --------------------------------------------------------------------------------------

void GegnerPunisher::Vanish() {
    if (ShowSummary == true)
        SoundManager.StopSong(MUSIC::PUNISHER, false);
    else
        SoundManager.FadeSong(MUSIC::PUNISHER, -2.0f, 0, false);

    Handlung = GEGNER::SPECIAL;
    Energy = 1.0f;
    Destroyable = false;
}

// --------------------------------------------------------------------------------------
// Punisher Explodes
// --------------------------------------------------------------------------------------

void GegnerPunisher::GegnerExplode() {
    for (int p = 0; p < NUMPLAYERS; ++p) {
        if (Player[p].PunisherActive && !Player[p].InfiniteTime)
            Player[p].TimeRemaining = std::min(999.0f, Player[p].TimeRemaining + 100.0f);
        Player[p].PunisherActive = false;
    }

    SoundManager.SetSongVolume(MUSIC::STAGEMUSIC, 0);
    SoundManager.FadeSong(MUSIC::STAGEMUSIC, 2.0f, 100, true);
}
