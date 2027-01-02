/**
 *
 *  Copyright (C) 2011-2015 Scott R. Smith
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is
 *  furnished to do so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in
 *  all copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 *  THE SOFTWARE.
 *
 */

#ifndef _SDL_FMOD_H_
#define _SDL_FMOD_H_

#include <SDL3_mixer/SDL_mixer.h>
#include "SDL_port.hpp"
#include "Logdatei.hpp"

using SOUND_SAMPLE = MIX_Audio;
struct MUSIC_MODULE;

#ifdef __cplusplus
extern "C" {
#endif

enum FSOUND_DEFINES {
    FSOUND_FREE = -1,
    FSOUND_LOADMEMORY = 0x01,
    FSOUND_LOOP_OFF = 0x02,
    FSOUND_LOOP_NORMAL = 0x04,
    FSOUND_INIT_USEDEFAULTMIDISYNTH = 0x08
};

signed char SOUND_Init(int mixrate, int maxsoftwarechannels, unsigned int flags);
void SOUND_Close();
int SOUND_GetMaxChannels();
signed char SOUND_SetPan(int channel, int pan);

MUSIC_MODULE *MUSIC_LoadSong(const char *filename);
signed char MUSIC_PlaySong(MUSIC_MODULE *music, bool loop = true);
signed char MUSIC_IsPlaying(MUSIC_MODULE *music);
signed char MUSIC_FreeSong(MUSIC_MODULE *music);
signed char MUSIC_StopSong(MUSIC_MODULE *music);
signed char MUSIC_SetPaused(MUSIC_MODULE *music, signed char pause);
signed char MUSIC_GetPaused(MUSIC_MODULE *music);
signed char MUSIC_SetMasterVolume(MUSIC_MODULE *music, int volume);
void MUSIC_StopAllSongs();
signed char MUSIC_IsFinished(MUSIC_MODULE *music);

MIX_Audio *SOUND_Sample_Load(int index, const char *filename, unsigned int inputmode, int offset, int length);

// A nonpositive frequency keeps the original rate of this sample.
int SOUND_PlaySound(int channel, MIX_Audio *chunk, bool looped, int frequency = 0);
float SOUND_GetFrequencyRatio(int channel);

void SOUND_Sample_Free(MIX_Audio *chunk);
signed char SOUND_IsPlaying(int channel);
int SOUND_GetVolume(int channel);
signed char SOUND_SetVolume(int channel, int volume);
signed char SOUND_StopSound(int channel);

// DKS - Added:
signed char SOUND_SetPaused(int channel, signed char paused);
signed char SOUND_GetPaused(int channel);

#ifdef __cplusplus
}
#endif

#endif /* _SDL_FMOD_H_ */
