// --------------------------------------------------------------------------------------
// The button for the shoot platform
//
// A button that moves a shooting platform up when fired the longer you shoot, the more it accelerates the
// platform
// --------------------------------------------------------------------------------------

#include "Trigger_ShootButton.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerShootButton::GegnerShootButton(GegnerClass *Plattform) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::RECHTS;
    Energy = 100;
    Value1 = 0;
    Value2 = 0;
    ChangeLight = false;
    Destroyable = true;
    TestBlock = false;
    AnimEnde = 2;
    AnimSpeed = 5.0f;
    pPlattForm = Plattform;
    SmokeCount = 0.1f;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerShootButton::DoDraw() {
    // Render button
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase,
                                           0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// ShootButton
// --------------------------------------------------------------------------------------

void GegnerShootButton::DoKI() {
    SimpleAnimation();

    // The parent has already moved in this step. Keep the sprite and hitbox
    // together, including when multiple physics steps run between frames.
    xPos = pPlattForm->xPos + 41.0f;
    yPos = pPlattForm->yPos - 8.0f;

    bool powered = Energy < 100.0f;
    for (int p = 0; p < NUMPLAYERS && !powered; ++p) {
        if (Player[p].LightningButtonContact(*this) >= 0.0f) {
            RegisterHit(&Player[p]);
            if (!SoundManager.WaveIsPlaying(SOUND::HIT + HitSound))
                SoundManager.PlayWave(100, 128, 21000 + SDL_rand(1000), SOUND::HIT + HitSound);
            powered = true;
        }
    }
    if (powered) {
        Energy = 100.0f;
        pPlattForm->yAcc = -3.0f;

        pPlattForm->Value2 = 1;

        // Emitting flame
        //
        SmokeCount -= Timer.sync(1.0f);
        if (SmokeCount <= 0.0f) {
            SmokeCount = 0.2f;
            Projectiles.PushProjectile(pPlattForm->xPos + 23.0f + static_cast<float>(GetRandom(4)),
                                       pPlattForm->yPos - 15.0f, FEUERFALLE3);
            PartikelSystem.PushPartikel(pPlattForm->xPos + 33.0f + static_cast<float>(GetRandom(2)),
                                        pPlattForm->yPos + 40.0f, FLUGSACKSMOKE);
            PartikelSystem.PushPartikel(pPlattForm->xPos + 51.0f + static_cast<float>(GetRandom(2)),
                                        pPlattForm->yPos + 40.0f, FLUGSACKSMOKE2);
            PartikelSystem.PushPartikel(pPlattForm->xPos + 48.0f + static_cast<float>(GetRandom(2)),
                                        pPlattForm->yPos + 40.0f, FUNKE);
        }
    } else if (static_cast<int>(pPlattForm->yPos) < pPlattForm->Value1)
        pPlattForm->yAcc = 3.0f;
}

// --------------------------------------------------------------------------------------
// ShootButton Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerShootButton::GegnerExplode() {}
