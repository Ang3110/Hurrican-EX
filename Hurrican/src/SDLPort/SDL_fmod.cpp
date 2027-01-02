/**
 *
 *  Copyright (C) 2011-2012 Scott R. Smith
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

#include "SDL_fmod.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#if defined(USE_OPENMPT)
#include <libopenmpt/libopenmpt.h>
#endif

struct MUSIC_MODULE {
#if defined(USE_OPENMPT)
    openmpt_module *decoder;
    SDL_AudioStream *stream;
#else
    MIX_Audio *decoder;
#endif
    float gain = 1.0f;
    bool looped = true;
    bool paused = false;
};

namespace {
MIX_Mixer *mixer = nullptr;
MIX_Track *musicTrack = nullptr;
MUSIC_MODULE *current = nullptr;
std::vector<MIX_Track *> effects;
SDL_PropertiesID repeat = 0;

MIX_Track *effect(int channel) {
    return channel >= 0 && channel < static_cast<int>(effects.size()) ? effects[channel] : nullptr;
}

float gain(int volume) {
    return std::clamp(volume, 0, 255) / 255.0f;
}

#if defined(USE_OPENMPT)
SDL_AudioSpec musicSpec{SDL_AUDIO_F32, 2, 48000};

// The mixer requests interleaved PCM only while this song is playing. The
// decoder remains at its current position when another song interrupts it.
void SDLCALL decodeMusic(void *userdata, SDL_AudioStream *stream, int bytes, int) {
    auto *decoder = static_cast<openmpt_module *>(userdata);
    constexpr int bytesPerFrame = 2 * sizeof(float);
    float pcm[1024 * 2];
    while (bytes > 0) {
        const int frames = std::min(1024, (bytes + bytesPerFrame - 1) / bytesPerFrame);
        const int read = static_cast<int>(openmpt_module_read_interleaved_float_stereo(
            decoder, musicSpec.freq, frames, pcm));
        if (read == 0 || !SDL_PutAudioStreamData(stream, pcm, read * bytesPerFrame))
            break;
        bytes -= read * bytesPerFrame;
    }
}
#endif

bool startMusic(MUSIC_MODULE *song, bool restart) {
    if (!song || !musicTrack)
        return false;
    MUSIC_StopAllSongs();
    SDL_PropertiesID options = 0;
#if defined(USE_OPENMPT)
    if (restart) {
        SDL_ClearAudioStream(song->stream);
        openmpt_module_set_position_seconds(song->decoder, 0.0);
        openmpt_module_set_repeat_count(song->decoder, song->looped ? -1 : 0);
    }
    if (!MIX_SetTrackAudioStream(musicTrack, song->stream))
        return false;
#else
    (void)restart;
    if (!MIX_SetTrackAudio(musicTrack, song->decoder))
        return false;
    options = song->looped ? repeat : 0;
#endif
    current = song;
    song->paused = false;
    if (MIX_SetTrackGain(musicTrack, song->gain) && MIX_PlayTrack(musicTrack, options))
        return true;
    MUSIC_StopSong(song);
    return false;
}
} // namespace

signed char SOUND_Init(int mixrate, int maxsoftwarechannels, unsigned int) {
    if (!MIX_Init()) {
        std::cerr << "SDL3_mixer initialization failed: " << SDL_GetError() << std::endl;
        return 0;
    }

    const SDL_AudioSpec spec{SDL_AUDIO_F32, 2, mixrate};
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if (mixer) {
        musicTrack = MIX_CreateTrack(mixer);
        for (int i = 0; i < maxsoftwarechannels; ++i) {
            auto *track = MIX_CreateTrack(mixer);
            if (!track)
                break;
            effects.push_back(track);
        }
    }
    repeat = SDL_CreateProperties();
    if (!musicTrack || effects.empty() || !repeat || !SDL_SetNumberProperty(repeat, MIX_PROP_PLAY_LOOPS_NUMBER, -1)) {
        std::cerr << "SDL3_mixer audio setup failed: " << SDL_GetError() << std::endl;
        SOUND_Close();
        return 0;
    }
#if defined(USE_OPENMPT)
    musicSpec.freq = mixrate;
#endif
    std::cout << "SDL3_mixer initialized at " << mixrate << " Hz" << std::endl;
    return 1;
}

void SOUND_Close() {
    MUSIC_StopAllSongs();
    if (repeat)
        SDL_DestroyProperties(repeat);
    repeat = 0;
    effects.clear();
    musicTrack = nullptr;
    if (mixer)
        MIX_DestroyMixer(mixer); // Also destroys its tracks and closes the audio device.
    mixer = nullptr;
    MIX_Quit();
}

int SOUND_GetMaxChannels() {
    return static_cast<int>(effects.size());
}

signed char SOUND_SetPan(int channel, int pan) {
    auto *track = effect(channel);
    if (!track)
        return 0;
    // Centered effects keep their original stereo image.
    const MIX_StereoGains stereo{gain(255 - pan), gain(pan)};
    return MIX_SetTrackStereo(track, pan == 128 ? nullptr : &stereo);
}

MUSIC_MODULE *MUSIC_LoadSong(const char *filename) {
#if defined(USE_OPENMPT)
    const auto buffer = LoadFileToMemory(filename);
    if (buffer.empty())
        return nullptr;
    auto *decoder = openmpt_module_create_from_memory2(buffer.data(), buffer.size() - 1, openmpt_log_func_silent,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
    if (!decoder)
        return nullptr;
    auto *stream = SDL_CreateAudioStream(&musicSpec, &musicSpec);
    if (stream && SDL_SetAudioStreamGetCallback(stream, decodeMusic, decoder))
        return new MUSIC_MODULE{decoder, stream};
    SDL_DestroyAudioStream(stream);
    openmpt_module_destroy(decoder);
    return nullptr;
#else
    auto *decoder = MIX_LoadAudio(mixer, filename, false);
    return decoder ? new MUSIC_MODULE{decoder} : nullptr;
#endif
}

signed char MUSIC_PlaySong(MUSIC_MODULE *song, bool loop) {
    if (!song)
        return 0;
    song->looped = loop;
    return startMusic(song, true);
}

signed char MUSIC_IsPlaying(MUSIC_MODULE *song) {
    return song && current == song && MIX_TrackPlaying(musicTrack);
}

signed char MUSIC_StopSong(MUSIC_MODULE *song) {
    if (!song || current != song)
        return 0;
    MIX_StopTrack(musicTrack, 0);
    // Detach under the mixer's track lock before seeking or freeing decoder data.
#if defined(USE_OPENMPT)
    MIX_SetTrackAudioStream(musicTrack, nullptr);
#else
    MIX_SetTrackAudio(musicTrack, nullptr);
#endif
    current = nullptr;
    return 1;
}

signed char MUSIC_FreeSong(MUSIC_MODULE *song) {
    if (!song)
        return 0;
    MUSIC_StopSong(song);
#if defined(USE_OPENMPT)
    SDL_DestroyAudioStream(song->stream);
    openmpt_module_destroy(song->decoder);
#else
    MIX_DestroyAudio(song->decoder);
#endif
    delete song;
    return 1;
}

signed char MUSIC_SetPaused(MUSIC_MODULE *song, signed char pause) {
    if (!song)
        return 0;
    if (current != song)
        return !pause && startMusic(song, !song->paused);
    if (!(pause ? MIX_PauseTrack(musicTrack) : MIX_ResumeTrack(musicTrack)))
        return 0;
    song->paused = pause != 0;
    return 1;
}

signed char MUSIC_GetPaused(MUSIC_MODULE *song) {
    return song && song->paused;
}

signed char MUSIC_SetMasterVolume(MUSIC_MODULE *song, int volume) {
    if (!song)
        return 0;
    song->gain = gain(volume);
    return song != current || MIX_SetTrackGain(musicTrack, song->gain);
}

void MUSIC_StopAllSongs() {
    MUSIC_StopSong(current);
}

signed char MUSIC_IsFinished(MUSIC_MODULE *song) {
    return !MUSIC_IsPlaying(song) && !MUSIC_GetPaused(song);
}

MIX_Audio *SOUND_Sample_Load(int, const char *filename, unsigned int inputmode, int, int length) {
    if (inputmode & FSOUND_LOADMEMORY) {
        auto *io = SDL_IOFromConstMem(filename, length);
        return io ? MIX_LoadAudio_IO(mixer, io, true, true) : nullptr;
    }
    return MIX_LoadAudio(mixer, filename, true);
}

int SOUND_PlaySound(int channel, MIX_Audio *sample, bool looped, int frequency) {
    if (channel == FSOUND_FREE) {
        const auto it = std::find_if(effects.begin(), effects.end(), [](MIX_Track *track) {
            return !MIX_TrackPlaying(track) && !MIX_TrackPaused(track);
        });
        if (it == effects.end())
            return -1;
        channel = static_cast<int>(it - effects.begin());
    }
    auto *track = effect(channel);
    if (!track || !sample)
        return -1;

    // The game's Hz values refer to the WAV, not the output device. Always
    // set the ratio on reuse, even when the next sound plays at its native rate.
    float ratio = 1.0f;
    if (frequency > 0) {
        SDL_AudioSpec spec{};
        if (!MIX_GetAudioFormat(sample, &spec) || spec.freq <= 0)
            return -1;
        ratio = std::clamp(static_cast<float>(frequency) / spec.freq, 0.01f, 100.0f);
    }
    if (!MIX_SetTrackAudio(track, sample) || !MIX_SetTrackFrequencyRatio(track, ratio) ||
        !MIX_PlayTrack(track, looped ? repeat : 0))
        return -1;
    return channel;
}

float SOUND_GetFrequencyRatio(int channel) {
    auto *track = effect(channel);
    return track ? MIX_GetTrackFrequencyRatio(track) : 0.0f;
}

void SOUND_Sample_Free(MIX_Audio *sample) {
    MIX_DestroyAudio(sample);
}

signed char SOUND_IsPlaying(int channel) {
    auto *track = effect(channel);
    return track && MIX_TrackPlaying(track);
}

int SOUND_GetVolume(int channel) {
    auto *track = effect(channel);
    return track ? static_cast<int>(std::lround(MIX_GetTrackGain(track) * 255.0f)) : 0;
}

signed char SOUND_SetVolume(int channel, int volume) {
    auto *track = effect(channel);
    return track && MIX_SetTrackGain(track, gain(volume));
}

signed char SOUND_StopSound(int channel) {
    auto *track = effect(channel);
    return track && MIX_StopTrack(track, 0);
}

signed char SOUND_SetPaused(int channel, signed char paused) {
    auto *track = effect(channel);
    return track && (paused ? MIX_PauseTrack(track) : MIX_ResumeTrack(track));
}

signed char SOUND_GetPaused(int channel) {
    auto *track = effect(channel);
    return track && MIX_TrackPaused(track);
}
