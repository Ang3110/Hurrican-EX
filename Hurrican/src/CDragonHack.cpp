// File : CDragonHack.cpp

// --------------------------------------------------------------------------------------
//
// Class for the dragon flying around in the background at the tower level
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "CDragonHack.hpp"
#include "Tileengine.hpp"
#include "Timer.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

CDragonHack::CDragonHack() {
    m_GFX.LoadImage("drache_klein.png", 160, 160, 160, 40, 1, 4);

    m_AnimCount = 0.0f;
    m_xPos = 0.0f;
    m_yPos = 0.0f;
    m_xSpeed = 0.0f;
    m_ySpeed = 0.0f;
    m_State = DragonState::WAIT;

    m_AppearCount = 5.0f;
}

// --------------------------------------------------------------------------------------
// Destructor
// --------------------------------------------------------------------------------------

CDragonHack::~CDragonHack() {}

// --------------------------------------------------------------------------------------
// Flying around
// --------------------------------------------------------------------------------------

void CDragonHack::Run() {
    m_AnimCount += Timer.sync(3.0f);

    if (m_AnimCount >= 4.0f)
        m_AnimCount = 0.0f;

    switch (m_State) {
        // Not to be seen
        case DragonState::WAIT: {
            if (m_AppearCount > 0.0f)
                m_AppearCount -= Timer.sync(1.0f);
            else {
                m_AppearCount = 20.0f;
                m_State = DragonState::FLY;
                const auto view = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, true);
                const float left = TileEngine.IsCoopSplit() ? TileEngine.CoopView(0).x : view.left;
                const float top = TileEngine.IsCoopSplit() ? TileEngine.CoopView(0).y : TileEngine.YOffset;
                const float width = TileEngine.IsCoopSplit() ? TileEngine.CoopView(0).w : view.right - left;

                // from left
                if (GetRandom(2) == 0) {
                    m_xPos = left - 160.0f;
                    m_xSpeed = 10.0f;
                }

                // from right
                else {
                    m_xPos = left + width + 160.0f;
                    m_xSpeed = -10.0f;
                }

                m_yPos = top + 200.0f;
                m_ySpeed = static_cast<float>(GetRandom(9) - 4) / 5.0f;
            }
        } break;

        // Let fly until he is out of the picture
        case DragonState::FLY: {
            m_xPos += Timer.sync(m_xSpeed);
            m_yPos += Timer.sync(m_ySpeed);

            // Outside the visible area? Then make it disappear
            if (!TileEngine.IsInPlayerViews(m_xPos - 260.0f, m_yPos - 240.0f, m_xPos + 260.0f, m_yPos + 240.0f)) {
                m_State = DragonState::WAIT;
                m_AppearCount = GetRandom(100) + 50.0f;
            }
        } break;
    }
}

void CDragonHack::Draw() {
    if (m_State == DragonState::FLY)
        m_GFX.RenderSprite(m_xPos - TileEngine.XOffset, m_yPos - TileEngine.YOffset,
                           static_cast<int>(m_AnimCount), 0xDDFFFFFF, m_xSpeed > 0.0f);
}
