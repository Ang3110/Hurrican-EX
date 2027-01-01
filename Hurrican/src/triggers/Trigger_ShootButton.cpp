// --------------------------------------------------------------------------------------
// Der Button für die Shootplattform
//
// Ein Button, der bei Beschuss eine ShootPlattform nach oben befördert
// je länger man schiesst, um so mehr beschleunigt die Plattform
// --------------------------------------------------------------------------------------

#include "Trigger_ShootButton.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Konstruktor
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
// Rendern
// --------------------------------------------------------------------------------------

void GegnerShootButton::DoDraw() {
    // Button rendern
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase,
                                           0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// ShootButton KI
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
                SoundManager.PlayWave(100, 128, 21000 + GetRandom(1000), SOUND::HIT + HitSound);
            powered = true;
        }
    }
    if (powered) {
        Energy = 100.0f;
        pPlattForm->yAcc = -3.0f;

        pPlattForm->Value2 = 1;

        // Flamme ausgeben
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
// ShootButton explodiert (nicht)
// --------------------------------------------------------------------------------------

void GegnerShootButton::GegnerExplode() {}
