// Run with CTest. The test uses a virtual controller and SDL's dummy audio device.
#include "DX8Joystick.hpp"
#include "SDL_fmod.hpp"
#include <SDL3/SDL_main.h>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>

Logdatei Protokoll;

#define CHECK(expr) do { if (!(expr)) { \
    std::cerr << "Check failed at line " << __LINE__ << ": " #expr << " (" << SDL_GetError() << ")\n"; \
    return 1; \
} } while (false)

int main(int, char **) {
    CHECK(SDL_Init(SDL_INIT_GAMEPAD | SDL_INIT_AUDIO));
    SDL_Surface *font = IMG_Load("data/textures/menufont.png");
    CHECK(font && font->w == 448 && font->h == 336);
    SDL_DestroySurface(font);

    SDL_VirtualJoystickDesc desc{};
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = 15;
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    CHECK(id != 0);
    SDL_Joystick *joystick = SDL_OpenJoystick(id);
    CHECK(joystick);
    DirectJoystickClass pad;
    CHECK(pad.Init(id) && pad.Instance() == id && pad.HasControllerMapping());
    CHECK(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_SOUTH, true));
    CHECK(SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MAX));
    CHECK(SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFTX, SDL_JOYSTICK_AXIS_MIN));
    SDL_UpdateJoysticks();
    CHECK(pad.Update(DefaultStickDeadzone));
    CHECK(pad.ButtonEnterPressed() && pad.ButtonPressed(CONTROLLER_RT));
    CHECK(!pad.ButtonStartPressed() && pad.PressedBinding() == CONTROLLER_RT);
    CHECK(pad.AutomaticDirectionPressed(PadDirection::Left));
    CHECK(SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN));
    SDL_UpdateJoysticks();
    CHECK(pad.Update(DefaultStickDeadzone) && !pad.ButtonPressed(CONTROLLER_RT));
    CHECK(!pad.ButtonStartPressed());
    CHECK(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_SOUTH, false));
    CHECK(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_START, true));
    SDL_UpdateJoysticks();
    CHECK(pad.Update(DefaultStickDeadzone) && pad.ButtonStartPressed());
    CHECK(!pad.ButtonPressed(CONTROLLER_RT) && pad.PressedBinding() < 0);
    CHECK(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_START, false));
    CHECK(SDL_DetachVirtualJoystick(id));
    CHECK(!pad.IsAttached());
    pad.Exit(0);
    SDL_CloseJoystick(joystick);

    // Exercise the two Linux profiles reported upstream, using the mappings
    // shipped in this build even when the host OS is macOS or Windows.
    std::ifstream database("data/gamecontrollerdb.txt");
    CHECK(database);
    int tested = 0;
    for (std::string line; std::getline(database, line);) {
        const bool saitek = line.find(",Saitek P220,") != std::string::npos;
        if ((!saitek && line.find(",FF GP1,") == std::string::npos) ||
            line.find("platform:Linux") == std::string::npos)
            continue;
        line.erase(line.find("platform:Linux"));
        desc.type = SDL_JOYSTICK_TYPE_UNKNOWN;
        desc.name = saitek ? "Test P220" : "Test FF-GP1";
        desc.nbuttons = saitek ? 8 : 12;
        desc.naxes = saitek ? 3 : 4;
        desc.nhats = saitek ? 0 : 1;
        const SDL_JoystickID device = SDL_AttachVirtualJoystick(&desc);
        CHECK(device && SDL_SetGamepadMapping(device, line.c_str()));
        joystick = SDL_OpenJoystick(device);
        CHECK(joystick && pad.Init(device) && pad.HasControllerMapping());
        CHECK(SDL_SetJoystickVirtualButton(joystick, 7, true));
        SDL_UpdateJoysticks();
        CHECK(pad.Update(DefaultStickDeadzone));
        CHECK(pad.PressedBinding() == (saitek ? CONTROLLER_LT : CONTROLLER_RT));
        CHECK(!pad.ButtonStartPressed());
        CHECK(SDL_SetJoystickVirtualButton(joystick, 7, false));
        CHECK(SDL_SetJoystickVirtualButton(joystick, 0, true));
        SDL_UpdateJoysticks();
        CHECK(pad.Update(DefaultStickDeadzone) && !pad.ButtonStartPressed());
        CHECK(SDL_SetJoystickVirtualButton(joystick, 0, false));
        if (saitek) {
            CHECK(SDL_SetJoystickVirtualButton(joystick, 5, true));
            SDL_UpdateJoysticks();
            CHECK(pad.Update(DefaultStickDeadzone) && pad.ButtonPressed(CONTROLLER_RT));
            CHECK(!pad.ButtonStartPressed());
            CHECK(SDL_SetJoystickVirtualButton(joystick, 5, false));
            CHECK(SDL_SetJoystickVirtualButton(joystick, 4, true));
            CHECK(SDL_SetJoystickVirtualButton(joystick, 6, true));
            SDL_UpdateJoysticks();
            CHECK(pad.Update(DefaultStickDeadzone) && !pad.ButtonStartPressed());
            SDL_Delay(625);
            CHECK(pad.Update(DefaultStickDeadzone) && pad.ButtonStartPressed());
            CHECK(SDL_SetJoystickVirtualButton(joystick, 4, false));
            SDL_UpdateJoysticks();
            CHECK(pad.Update(DefaultStickDeadzone) && !pad.ButtonStartPressed());
        } else {
            CHECK(SDL_SetJoystickVirtualButton(joystick, 9, true));
            SDL_UpdateJoysticks();
            CHECK(pad.Update(DefaultStickDeadzone) && pad.ButtonStartPressed());
        }
        CHECK(SDL_DetachVirtualJoystick(device));
        CHECK(!pad.Update(DefaultStickDeadzone) && !pad.ButtonStartPressed());
        pad.Exit(0);
        SDL_CloseJoystick(joystick);
        ++tested;
    }
    CHECK(tested == 2);

    desc.name = "Test unmapped joystick";
    desc.nbuttons = 8;
    desc.naxes = 6;
    const auto rawId = SDL_AttachVirtualJoystick(&desc);
    CHECK(rawId && pad.Init(rawId) && !pad.HasControllerMapping());
    joystick = SDL_OpenJoystick(rawId);
    CHECK(joystick && SDL_SetJoystickVirtualButton(joystick, 7, true));
    SDL_UpdateJoysticks();
    CHECK(pad.Update(DefaultStickDeadzone) && pad.PressedBinding() == 7 && !pad.ButtonStartPressed());
    CHECK(SDL_SetJoystickVirtualButton(joystick, 7, false));
    CHECK(SDL_SetJoystickVirtualAxis(joystick, 5, SDL_JOYSTICK_AXIS_MAX));
    SDL_UpdateJoysticks();
    CHECK(pad.Update(DefaultStickDeadzone) && pad.PressedBinding() == CONTROLLER_RT);
    CHECK(pad.ButtonPressed(CONTROLLER_RT) && !pad.ButtonStartPressed());
    CHECK(SDL_DetachVirtualJoystick(rawId));
    pad.Exit(0);
    SDL_CloseJoystick(joystick);

    CHECK(SOUND_Init(48000, 2, 0));
    CHECK(SOUND_GetMaxChannels() == 2);
    auto *sound = SOUND_Sample_Load(0, "data/sfx/ammo.wav", 0, 0, 0);
    CHECK(sound);
    SDL_AudioSpec sampleSpec{};
    CHECK(MIX_GetAudioFormat(sound, &sampleSpec) && sampleSpec.freq > 0);
    const int high = SOUND_PlaySound(FSOUND_FREE, sound, true, sampleSpec.freq * 2);
    CHECK(high >= 0 && SOUND_GetFrequencyRatio(high) == 2.0f);
    CHECK(SOUND_StopSound(high));
    const int low = SOUND_PlaySound(FSOUND_FREE, sound, true, sampleSpec.freq / 2);
    CHECK(low == high && std::abs(SOUND_GetFrequencyRatio(low) - 0.5f) < 0.001f);
    CHECK(SOUND_StopSound(low));
    const int channel = SOUND_PlaySound(FSOUND_FREE, sound, true);
    CHECK(channel == low && SOUND_GetFrequencyRatio(channel) == 1.0f);
    CHECK(channel >= 0 && SOUND_SetVolume(channel, 123));
    CHECK(SOUND_SetPan(channel, 32) && SOUND_SetPan(channel, 128));
    CHECK(SOUND_SetPaused(channel, true) && SOUND_GetPaused(channel));
    const int other = SOUND_PlaySound(FSOUND_FREE, sound, true);
    CHECK(other >= 0 && other != channel);
    CHECK(SOUND_PlaySound(FSOUND_FREE, sound, false) == -1);
    CHECK(SOUND_StopSound(other) && SOUND_SetPaused(channel, false));

    auto *menu = MUSIC_LoadSong("data/music/menu.it");
    auto *clear = MUSIC_LoadSong("data/music/stageclear.it");
    CHECK(menu && clear && MUSIC_PlaySong(menu, true));
    SDL_Delay(150);
    CHECK(MUSIC_IsPlaying(menu) && MUSIC_SetMasterVolume(menu, 0));
    CHECK(SOUND_IsPlaying(channel) && SOUND_GetVolume(channel) == 123);
    CHECK(MUSIC_SetPaused(menu, true) && MUSIC_GetPaused(menu));
    CHECK(MUSIC_PlaySong(clear, false) && MUSIC_IsPlaying(clear));
    const Uint64 deadline = SDL_GetTicks() + 10000;
    while (MUSIC_IsPlaying(clear) && SDL_GetTicks() < deadline)
        SDL_Delay(25);
    CHECK(MUSIC_IsFinished(clear));
    CHECK(MUSIC_SetPaused(menu, false));
    SDL_Delay(150);
    CHECK(MUSIC_IsPlaying(menu) && !MUSIC_IsPlaying(clear));
    CHECK(MUSIC_FreeSong(menu) && MUSIC_FreeSong(clear));
    CHECK(SOUND_StopSound(channel));
    SOUND_Sample_Free(sound);
    SOUND_Close();
    SDL_Quit();
    return 0;
}
