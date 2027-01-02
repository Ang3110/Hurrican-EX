// --------------------------------------------------------------------------------------
// The Fade Music Trigger
//
// Fade the stage theme in or out
// Value1 : 0 = fade, 1 = Fade in
// Value2 : Distance to the player from which the trigger is activated
// --------------------------------------------------------------------------------------

#include "Trigger_FadeMusic.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFadeMusic::GegnerFadeMusic(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Value1 = Wert1;
    Value2 = SOUND::TRIGGER_START + Wert2;
    ChangeLight = Light;
    Destroyable = false;
    Energy = 100;
    DontMove = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFadeMusic::DoKI() {
    // Is the trigger close enough to the player that it is activated?
    if (PlayerAbstand() <= 150) {
        // Music Excerpt
        if (Value1 == 0) {
            // Does the level music play at all or does not fade (or fade)?
            // DKS - No need to check for this, overhauled sound manager:
            // if (MUSIC::IsPlaying(SoundManager.its_Songs[MUSIC::STAGEMUSIC]->SongData))// &&
            // SoundManager.its_Songs[MUSIC::STAGEMUSIC]->FadingVolume >= 0.0f)
            SoundManager.FadeSong(MUSIC::STAGEMUSIC, -1.0f, 0, true);
        }

        // Music monofilament
        if (Value1 == 1) {
            // Is the level music off or is it not already fade or just out?
            // DKS - No need to check for this, overhauled sound manager:
            // if (FMUSIC::GetPaused(SoundManager.its_Songs[MUSIC::STAGEMUSIC]->SongData)) //&&
            // SoundManager.its_Songs[MUSIC::STAGEMUSIC]->FadingVolume <= 0.0f)
            SoundManager.FadeSong(MUSIC::STAGEMUSIC, 1.0f, 100, true);
        }

        // SoundTrigger Exploit
        if (Value1 == 2) {
            // Is the track playing without a fade?
            // if (SoundManager.its_Sounds[Value2]->FadeMode != FADEMODE_OUT)
            SoundManager.FadeWave(Value2, FadeModeEnum::OUT);
        }

        // SoundTrigger Fade in
        if (Value1 == 3) {
            // Is the sound off and not fade?
            // if (SoundManager.its_Sounds[Value2]->FadeMode != FADEMODE_IN)
            SoundManager.FadeWave(Value2, FadeModeEnum::IN);
        }
    }

    // DKS - Disabled, as RenderCircle is only used this once here and what is the point?
    //#ifndef NDEBUG
    //    if (DebugMode)
    //        RenderCircle(static_cast<float>(xPos + 20 - TileEngine.XOffset),
    //                     static_cast<float>(yPos + 20 - TileEngine.YOffset), 150, 0xFFFFFFFF);
    //#endif //NDEBUG
}

// --------------------------------------------------------------------------------------
// FadeMusic Explodes (not *g*)
// --------------------------------------------------------------------------------------

void GegnerFadeMusic::GegnerExplode() {}
