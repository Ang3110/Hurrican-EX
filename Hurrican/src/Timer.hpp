// File : Timer.h

// --------------------------------------------------------------------------------------
//
// Timer class for reading/calculating the frame rate and synchronizing the movements with the frame rate
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _TIMER_HPP_
#define _TIMER_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------
#include "SDL_port.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

class TimerClass {
  private:
    std::int64_t vergangeneFrames;  // Frames counted in the running average
    std::int64_t aktuelleZeit;      // The current time
    std::int64_t letzterFrame;      // Time of the previous frame
    float MoveSpeed;                // Movement units per second
    double ZeitFaktor;              // Scaling factor
    double DurchschnittFramerate;   // Average frame rate
    double FPSMinimum;              // Lowest measured frame rate
    double FPSMaximum;              // Highest measured frame rate

    double vergangeneZeit;     // Seconds since the previous frame
    double aktuelleFramerate;  // Current frame rate
    int maxFPS;                // Frame rate limit, or zero for unlimited
    
    float SpeedFaktor;

  public:
    TimerClass();                   // Constructor
    ~TimerClass() = default;        // Destructor
    void update();                  // Update timers and calculate times
    void wait();                    // Wait for maximum frame rate
    void wait(int Wert);            // Wait for the remaining part of a frame in milliseconds
    void SetMoveSpeed(float Wert);  // Set the base movement speed
    float GetMoveSpeed() const;     // Read the base movement speed
    void SetMaxFPS(int Wert);       // Set the frame rate limit
    int GetMaxFPS() const;          // Read the frame rate limit
    double getElapsed() const;      // Elapsed time in seconds
    double getFrameRate() const;    // Current FPS
    double getMinFrameRate() const; // Minimum FPS
    double getMaxFrameRate() const; // Maximum FPS
    double getAverageFPS() const;   // Read average FPS
    float getSpeedFactor() const;   // Get value with which the movements are calculated
    void setSpeedFactor(float Wert);// Set the speed factor
    void resetMaxMinFPS();          // Max and Min FPS reset
    void WriteLogValues();          // Write frame rate statistics to the log

    // Synchronize variable with the current framerate
    inline float sync(float val) const { return val * SpeedFaktor; }
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern TimerClass Timer;

#endif
