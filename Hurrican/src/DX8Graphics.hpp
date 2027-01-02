// File : DX8Graphics.hpp

// --------------------------------------------------------------------------------------
//
// Direct Graphics class for initializing DirectX8 also includes various graphics features to save
// screenshots, etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _DX8GRAPHICS_HPP_
#define _DX8GRAPHICS_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "SDL_port.hpp"

#include <array>
#include <vector>
#if defined(USE_GL2) || defined(USE_GL3)
#  include "cshader.hpp"
#  if defined(USE_FBO)
#    include "cfbo.hpp"
#  endif /* USE_FBO */
#endif /* USE_GL2 || USE_GL3 */

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------


enum class DisplayAspect { Automatic, Wide16x9, Wide16x10, Classic, Stretch, Count };
enum class SplitScreenType { Dynamic, OneScreen };
enum class TextureLayout { Sprite, Font, Repeat, MirrorRepeat, Parallax, VerticalParallax };

struct DisplayResolution {
    int width;
    int height;
};

struct DisplaySettings {
    static constexpr std::array<int, 10> brightnessGains{50, 63, 75, 88, 100, 110, 120, 130, 140, 150};
    int brightnessLevel = 4;
    int BrightnessGain() const { return brightnessGains[brightnessLevel]; }
    void LoadBrightnessGain(int gain);
    bool fullscreen = true;
    DisplayAspect aspect = DisplayAspect::Automatic;
    int width = 0;
    int height = 0;
    bool vsync = true;
    bool crt = false;
    bool textureFiltering = false;
    SplitScreenType splitScreenType = SplitScreenType::Dynamic;
};

enum class BlendModeEnum {
  ADDITIV,
  COLORKEY,
  WHITE,
  BRIGHTNESS
};

#if defined(USE_GL2) || defined(USE_GL3)
enum { PROGRAM_COLOR = 0, PROGRAM_TEXTURE, PROGRAM_RENDER, PROGRAM_TOTAL, PROGRAM_NONE };
#endif

// --------------------------------------------------------------------------------------
// Structures
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Structure for a 2D vertex
// --------------------------------------------------------------------------------------

// DKS - Removed unnecessary z-coordinate:
struct VERTEX2D {
    float x, y;      // x,y Koordinaten
    D3DCOLOR color;  // Vertex-Color
    float tu, tv;    // Texture coordinates
};

// DKS - Added
struct QUAD2D {
    VERTEX2D v1, v2, v3, v4;
};

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// DirectGraphics Class
// --------------------------------------------------------------------------------------

class DirectGraphicsClass {
  private:
    enum class shader_t {COLOR, TEXTURE, RENDER};

  private:
    DisplaySettings display;
    bool VSyncEnabled = false;
    void SetVSync(bool enabled);
    void ApplyFrameBrightness(int gainPercent);
    bool SetWindowMode(const DisplaySettings &settings);
    bool shadeWorldForeground = false;
    float hitBrightness = 0.0f;
    std::vector<VERTEX2D> shadedVertices;
    bool FilterMode;    // Linear filter on/off?
    const char *glextensions;
    shader_t use_shader;
    BlendModeEnum BlendMode;  // Additive, Colorkey or White mode activated?
    int MaxTextureUnits;
    bool SupportedETC1;
    bool SupportedPVRTC;
#if defined(USE_GL2) || defined(USE_GL3)
    GLuint ProgramCurrent;
    GLint hitUniform = -1;
    float lastHitBrightness = -1.0f;
    GLint NameTime;
    GLint NameOutputWidth;
    GLint NameOutputHeight;
    CShader Shaders[PROGRAM_TOTAL];
#endif
    glm::mat4x4 matProjWindow;

    SDL_Window *Window;
    SDL_GLContext GLcontext;
    SDL_Cursor *systemCursor = nullptr;
    SDL_Rect WindowView{};
    SDL_Rect RenderView{};
    SDL_Rect RenderRect{};
#if defined(USE_FBO)
    CFbo RenderBuffer;
    SDL_Rect FramebufferView{};
    SDL_Rect RequestedFramebufferView{};
    bool interfaceRendering = true;
    bool framebufferFullColor = false;
#endif
    void UpdateRenderTarget();
    glm::vec2 WindowToDrawable(glm::ivec2 position) const;
    glm::vec2 DrawableToInterface(glm::vec2 pixel) const;

  public:
    void SetHitBrightness(float amount) { hitBrightness = amount; }
    void SetWorldForegroundLighting(bool enabled) { shadeWorldForeground = enabled; }
    void ShowBackBuffer();  // Calling for Present
    void ShowBackBuffer(int brightnessGain);
    glm::vec2 WindowToInterface(glm::ivec2 position) const;
    glm::vec2 TouchToInterface(glm::vec2 normalized) const;
    void DisplayBuffer() { ShowBackBuffer(); }

    DirectGraphicsClass();   // Constructor
    ~DirectGraphicsClass();  // Destructor

    bool Init(const DisplaySettings &settings);
    const DisplaySettings &GetDisplaySettings() const { return display; }
    bool ApplyDisplaySettings(const DisplaySettings &settings);
    bool IsVSyncEnabled() const { return VSyncEnabled; }
    bool SupportsDisplayMenu() const;
    bool SupportsCrtFilter() const;
    std::vector<DisplayResolution> DisplayResolutions(bool fullscreen) const;
    bool Exit();  // D3D to be terminated
    bool SetDeviceInfo();

    bool TakeScreenshot(const char *filename);   // Taking a Screenshot
    void SetColorKeyMode();         // Alpha for Colorkey or
    void SetAdditiveMode();         // Using additive blending
    void SetWhiteMode();            // Fully white rendering
    void SetFilterMode(bool filteron);  // Linear texture filter on/off

    void RendertoBuffer(GLenum PrimitiveType,          // Draw into the buffer that is
                        std::uint32_t PrimitiveCount,  // copied to the back buffer
                        void *pVertexStreamZeroData);  // at the end of each frame.

    // DKS - SetTexture is now used for both GL and DirectX, and uses new TexturesystemClass:
    void SetTexture(int idx);
    bool ExtensionSupported(const char *ext);
    void SetupFramebuffers(bool force = false);
    void SetInterfaceRendering(bool enabled);
    int GetViewWidth() const { return RenderView.w; }
    DisplayResolution GetOutputResolution() const { return {RenderRect.w, RenderRect.h}; }
    float InterfaceLeft() const;
    void SetInterfaceView();
    void SetHorizontalView(float left);
    void SetGameViewport(const SDL_Rect &region, float left, float worldScale = 1.0f);
    bool EnsureGameStencil();
    void ClearBackBuffer();
#if (defined(USE_GL2) || defined(USE_GL3)) && defined(USE_FBO)
    void SelectBuffer(bool active);
#endif

    inline BlendModeEnum GetBlendMode() const { return BlendMode; }
    inline bool IsETC1Supported() const { return SupportedETC1; }
    inline bool IsPVRTCSupported() const { return SupportedPVRTC; }

    void FlipSurface(SDL_Surface* surface);
};



// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern DirectGraphicsClass DirectGraphics;  // DirectGraphics Class
extern glm::mat4x4 matProj;                  // Projection matrix
extern glm::mat4x4 matWorld;                 // World matrix
extern float DegreetoRad[360];              // Table with rotation values

#endif
