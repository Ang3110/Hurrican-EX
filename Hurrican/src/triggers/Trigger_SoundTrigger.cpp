// --------------------------------------------------------------------------------------
// The Sound Trigger
//
// Loads sound with the name "Value1.wav" (for Value1 == 1 e.g. "1.wav")
// Value2 : 0 = sound constantly looping and regulate volume depending on the player
//			1 = Play sound once at player distance < 100
//			2 = Constantly play sound at player distance < 100
// --------------------------------------------------------------------------------------

#include "Trigger_SoundTrigger.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSoundTrigger::GegnerSoundTrigger(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    Energy = 100;
    DontMove = true;
    Active = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSoundTrigger::DoKI() {
    switch (Value2) {
        // Sound loops, volume pending from player distance
        //
        case 0: {
            // Sound on the right volume and set the pitch
            //
            if (PlayerAbstand() < 700) {
                float xdiff = ((Player[0].xpos + 45.0f) - xPos);
                float ydiff = ((Player[0].ypos + 45.0f) - yPos);

                // DKS - Converted to float:
                float Abstand = sqrtf((xdiff * xdiff) + (ydiff * ydiff));

                // DKS - Sound is twice as loud here as it should be, and volume is
                //      adjusted against the global sound volume in the sound manager itself:
                // vol = static_cast<int>(100-static_cast<float>(Abstand/6.0f)) * 2;
                // vol = int (vol * SoundManager.g_sound_vol /100.0f);
                int pan = 128;

                int vol = static_cast<int>(100.0f - Abstand / 6.0f);
                if (vol < 0) {
                    vol = 0;
                } else {
                    // Is the sound to the left or right of the player?
                    //
                    if (xPos < Player[0].xpos + 45) {
                        pan = 128 - (100 - vol);
                        if (pan < 0)
                            pan = 0;
                    } else {
                        pan = 128 + (100 - vol);
                        if (pan > 255)
                            pan = 255;
                    }
                }

                // Play sound if it is not yet running or has been stopped in the menu
                //
                // DKS - Added function GetChannelWaveIsPlayingOn() to SoundManagerClass:
                int channel = SoundManager.GetChannelWaveIsPlayingOn(SOUND::TRIGGER_START + Value1);

                if (channel == -1 && vol > 0)
                    channel = SoundManager.PlayWave(vol, pan, 11025, SOUND::TRIGGER_START + Value1);

                // DKS - There are often multiple sound triggers close to one another and they
                //      often interfere with one another. I added a function
                //      SetPendingChannelVolumeAndPanning() that will accept these multiple
                //      requests and create a single result from all of them.
                // int channel = SoundManager.its_Sounds [SOUND::TRIGGER_START + Value1]->Channel;
                // SOUND::SetVolume (channel, vol);
                // SOUND::SetPan	 (channel, 128);
                if (channel >= 0)
                    SoundManager.SetPendingChannelVolumeAndPanning(channel, vol, pan);
            }

        } break;

        // Play sound once at a certain distance
        //
        case 1: {
            if (PlayerAbstand() < 100) {
                // DKS - added check for WaveIsPlaying:
                if (!SoundManager.WaveIsPlaying(SOUND::TRIGGER_START + Value1))
                    SoundManager.PlayWave(100, 128, 11025, SOUND::TRIGGER_START + Value1);
                Energy = 0.0f;
            }
        } break;

        // Always play sound at a certain distance
        //
        case 2: {
            if (PlayerAbstand() < 100) {
                // DKS - added check for WaveIsPlaying:
                if (!SoundManager.WaveIsPlaying(SOUND::TRIGGER_START + Value1))
                    SoundManager.PlayWave(100, 128, 11025, SOUND::TRIGGER_START + Value1);
                Energy = 0.0f;
            }
        } break;
    }
}

// --------------------------------------------------------------------------------------
// SoundTrigger Explodes (not *g*)
// --------------------------------------------------------------------------------------

void GegnerSoundTrigger::GegnerExplode() {}
