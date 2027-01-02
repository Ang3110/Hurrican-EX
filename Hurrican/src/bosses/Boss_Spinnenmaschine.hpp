#ifndef _BOSS_SPINNENMASCHINE_HPP_
#define _BOSS_SPINNENMASCHINE_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

constexpr float TIME_TILL_OPEN = 10.0f;
constexpr float TIME_TILL_CLOSE = 40.0f;

constexpr float TIME_TILL_HOCH = 30.0f;

enum class DeckelStateEnum {
  ZU,
  OFFEN,
  OEFFNEN,
  SCHLIESSEN
};

class GegnerSpinnenmaschine : public GegnerClass {
  private:
    int DisplayState;     // What can be seen on the monitor?
    int OldDisplayState;  // What can be seen on the monitor?
    int DeckelPhase;      // AnimPhase of the cover
    int AnimUnten;  // Current animation phase for the lower part

    DeckelStateEnum DeckelStatus;     // Current status (see #defines)
    DeckelStateEnum HochStatus;     // Status of the head (see #defines)

    float DeckelCount;    // Counter for sinusoidal movement of the raised lid
    float DeckelOffset;   // Actual offset (=sin(DeckelCount)*X)
    float SizeCount;
    float OpenCounter;  // Cunter when the lid opens
    float HochCounter;  // Conter when the head goes up
    float ShotDelay;

    float SpawnDelay;  // Delay to spit out enemy

    float SmokeDelay;   // Smoke counters
    float SmokeDelay2;  // Smoke counter for damage smoke

    float LightRayCount;  // Counter how wide the light cone is

    float DeathCount;

    bool AktionFertig;  // Action finished (open the cover, drive up/down)

    DirectGraphicsSprite Deckel;
    DirectGraphicsSprite Unten[2];
    DirectGraphicsSprite Display;
    DirectGraphicsSprite Strahl;

  public:
    GegnerSpinnenmaschine(int Wert1,
                          int Wert2,  // Constructor
                          bool Light);
    void DoDeckel();
    void DoHoch();
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
