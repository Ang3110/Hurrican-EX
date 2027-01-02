// File : Timer.cpp

// --------------------------------------------------------------------------------------
//
// Timer class for reading/calculating the frame rate and synchronizing the movements with the frame rate
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "Timer.hpp"
#include <algorithm>
#include "DX8Font.hpp"
#include "Globals.hpp"
#include "Logdatei.hpp"

// --------------------------------------------------------------------------------------
// Timer functions
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Initialize the frame timer
// --------------------------------------------------------------------------------------

TimerClass::TimerClass() {
    aktuelleZeit = 0;  // Set current time to 0
    letzterFrame = 0;  // The last frame also
    maxFPS = 0;        // Start with no frame rate limit
    vergangeneZeit = 1.0f;
    vergangeneFrames = 0;
    aktuelleFramerate = 0.0;
    FPSMinimum = 10000.0f;
    FPSMaximum = 0.0f;
    DurchschnittFramerate = 0;
    MoveSpeed = 10.0f;          // Move like 60 fps
    SpeedFaktor = 1.0f;

    letzterFrame = SDL_GetTicks();
    ZeitFaktor = 0.001f;
}

// --------------------------------------------------------------------------------------
// Update timers and calculate times
// --------------------------------------------------------------------------------------

void TimerClass::update() {
    aktuelleZeit = SDL_GetTicks();
    vergangeneZeit = std::max<std::int64_t>(0, aktuelleZeit - letzterFrame) * ZeitFaktor;
    letzterFrame = aktuelleZeit;

    // Consecutive loading and menu updates can share the same millisecond.
    // Keep the previous FPS sample and do not advance movement twice.
    if (vergangeneZeit == 0.0) {
        SpeedFaktor = 0.0f;
        return;
    }

    aktuelleFramerate = 1.0 / vergangeneZeit;
    FPSMaximum = std::max(FPSMaximum, aktuelleFramerate);
    FPSMinimum = std::min(FPSMinimum, aktuelleFramerate);
    ++vergangeneFrames;
    DurchschnittFramerate += (aktuelleFramerate - DurchschnittFramerate) / vergangeneFrames;

    // Calculate the speed factor
    SpeedFaktor = static_cast<float>(static_cast<double>(MoveSpeed) * vergangeneZeit);

    // Limitations
    constexpr float MAX_FACTOR = 2.0f;
    if (SpeedFaktor > MAX_FACTOR)
        SpeedFaktor = MAX_FACTOR;
}

// --------------------------------------------------------------------------------------
// Wait until the maximum set framerate is reached
// --------------------------------------------------------------------------------------

void TimerClass::wait() {
    if (maxFPS > 0)
        wait((1000 + maxFPS - 1) / maxFPS);
}

void TimerClass::wait(int milliseconds) {
    if (milliseconds <= 0)
        return;
    const auto elapsed = SDL_GetTicks() - static_cast<Uint64>(letzterFrame);
    if (elapsed < static_cast<Uint32>(milliseconds))
        SDL_Delay(static_cast<Uint32>(milliseconds) - elapsed);
}

// --------------------------------------------------------------------------------------
// Set the base movement speed per second
// --------------------------------------------------------------------------------------

void TimerClass::SetMoveSpeed(float Wert) {
    MoveSpeed = Wert;
}

// --------------------------------------------------------------------------------------
// Read the base movement speed
// --------------------------------------------------------------------------------------

float TimerClass::GetMoveSpeed() const {
    return MoveSpeed;
}

// --------------------------------------------------------------------------------------
// Set the frame rate limit
// --------------------------------------------------------------------------------------

void TimerClass::SetMaxFPS(int Wert) {
    maxFPS = Wert;  // Setting value
}

int TimerClass::GetMaxFPS() const {
    return maxFPS;
}

// --------------------------------------------------------------------------------------
// Return the time since the previous frame, in seconds
// --------------------------------------------------------------------------------------

double TimerClass::getElapsed() const {
    return vergangeneZeit;
}

// --------------------------------------------------------------------------------------
// Read the current frame rate
// --------------------------------------------------------------------------------------

double TimerClass::getFrameRate() const {
    return (aktuelleFramerate);  // Calculate Framerate and Return
}

// --------------------------------------------------------------------------------------
// Read the minimum frame rate
// --------------------------------------------------------------------------------------

double TimerClass::getMinFrameRate() const {
    return (FPSMinimum);
}

// --------------------------------------------------------------------------------------
// Read the maximum frame rate
// --------------------------------------------------------------------------------------

double TimerClass::getMaxFrameRate() const {
    return (FPSMaximum);
}

// --------------------------------------------------------------------------------------
// Read average FPS
// --------------------------------------------------------------------------------------

double TimerClass::getAverageFPS() const {
    return DurchschnittFramerate;
}

// --------------------------------------------------------------------------------------
// Get value with which the movements are calculated
// --------------------------------------------------------------------------------------
float TimerClass::getSpeedFactor() const {
    return SpeedFaktor;
}

// --------------------------------------------------------------------------------------
// Set the speed factor
// --------------------------------------------------------------------------------------
void TimerClass::setSpeedFactor(float Wert) {
    SpeedFaktor = Wert;
}

// --------------------------------------------------------------------------------------
// Max and Min FPS reset
// --------------------------------------------------------------------------------------

void TimerClass::resetMaxMinFPS() {
    FPSMaximum = 0.0f;
    FPSMinimum = 10000.0f;
    vergangeneFrames = 0;
    DurchschnittFramerate = aktuelleFramerate;
}

// --------------------------------------------------------------------------------------
// Save Max and Min and average FPS in log file
// --------------------------------------------------------------------------------------

void TimerClass::WriteLogValues() {
    Protokoll << "\nMaximum  FPS : " << static_cast<int>(FPSMaximum) << std::endl;
    Protokoll << "Minimum  FPS : " << static_cast<int>(FPSMinimum) << std::endl;
    Protokoll << "Average  FPS : " << static_cast<int>(DurchschnittFramerate) << std::endl;
}
