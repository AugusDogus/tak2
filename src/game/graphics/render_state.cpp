// The render state cache: the last value of every render state, so that only changes reach the hardware. Also packs colours.
#include "game/functions.h"
#include "game/gfx.h"
#include "game/light.h"
#include "math/color.h"

S32 gRenderStatesDeferred = 0;                      // drawing has begun, see RenderState__BeginDeferred
HwLight* gLoadedHwLights[4];                   // lights that are loaded into the GX slots
S32 gLoadedHwLightCount = 0;                   // how many of them
S32 gHwLightsDirty = 0;                        // they have to be loaded again
Color4 gAmbientColor = { 0.2f, 0.2f, 0.2f, 1.0f };  // ambient colour as it was asked for
static Color4 gUnusedLightColors[8] = { { 0.0f } }; // no code uses it: the type is a guess, one colour for each light of the chip
RenderState gRenderStateCache[kRenderState_Count];

// Float states are stored as their bits.
union StateBits {
    F32 f;
    S32 i;
};

// Forgets all states and sets the defaults.
extern "C" void RenderState__Reset()
{
    HwLight__OnStateReset();
    TextureStageState__Init();
    memset(gRenderStateCache, 0, sizeof(gRenderStateCache));
    RenderState__MarkAllDirty();
    RenderState__SetDefaults();
}

// Sets a state (RenderStateId) unless it is locked or already has the value. The handlers store the value in the cache.
// The states without a name here have no effect of their own.
extern "C" void RenderState__Change(int id, int value)
{
    RenderState* state = &gRenderStateCache[id];
    if (state->locked) return;
    if (state->value == value && !state->dirty) return;
    if (gRenderStatesDeferred) RenderState__Flush();
    switch (id) {
    case 0: RenderState__SetState0(value); break;
    case kRenderState_CullWinding: RenderState__SetCullWinding(value); break;
    case kRenderState_BlendMode: RenderState__SetBlendMode(value); break;
    case kRenderState_DepthFunc: RenderState__SetDepthFunc(value); break;
    case kRenderState_DepthTest: RenderState__SetDepthTest(value); break;
    case kRenderState_CullMode: RenderState__SetCullMode(value); break;
    case kRenderState_Color: RenderState__SetColor(value); break;
    case 21: RenderState__SetState21(value); break;
    case kRenderState_LightsChanged: HwLight__LoadActive(); break;
    case kRenderState_Fog:
        if (!gRenderSettings.fog && value == 1) break;
        RenderState__SetFog(value);
        if (SceneMgr__GetCurrentView()) View__ApplyFogEnable(SceneMgr__GetCurrentView(), value == 1);
        break;
    case kRenderState_FogMode: RenderState__SetFogMode(value); break;
    case kRenderState_FogColor: RenderState__SetFogColor(value); break;
    case kRenderState_FogStart: RenderState__SetFogStart(value); break;
    case kRenderState_FogEnd: RenderState__SetFogEnd(value); break;
    case kRenderState_FogDensity: RenderState__SetFogDensity(value); break;
    case kRenderState_FogRange: RenderState__SetFogRange(value); break;
    case kRenderState_AlphaTest: RenderState__SetAlphaTest(value); break;
    case kRenderState_AlphaRef: RenderState__SetAlphaRef(value); break;
    case kRenderState_AlphaFunc: RenderState__SetAlphaFunc(value); break;
    case 20: RenderState__SetState20(value); break;
    case kRenderState_Lighting: RenderState__SetLighting(value); break;
    case kRenderState_DepthWrite: RenderState__SetDepthWrite(value); break;
    case kRenderState_DepthRangeNear: RenderState__SetDepthRangeNear(value); break;
    case kRenderState_DepthRangeFar: RenderState__SetDepthRangeFar(value); break;
    case kRenderState_Unk25: RenderState__SetState25(value); break;
    case kRenderState_KonstAlpha1: RenderState__SetKonstAlpha1(value); break;
    case 27: RenderState__SetState27(value); break;
    case 28: RenderState__SetState28(value); break;
    case 29: RenderState__SetState29(value); break;
    case kRenderState_KonstAlpha0: RenderState__SetKonstAlpha0(value); break;
    case 15: break;
    default: break;
    }
}

// Makes the next change of a state count even if the value is the same. Locked states are left alone.
extern "C" void RenderState__MarkDirty(int id)
{
    RenderState* state = &gRenderStateCache[id];
    if (!state->locked) state->dirty = 1;
}

// Value of a state.
extern "C" int RenderState__Get(int id)
{
    RenderState* state = &gRenderStateCache[id];
    return state->value;
}

// Starts drawing with state 21, whose values 10 and 11 need no start. RenderState__OnBeginDeferred is empty on the GameCube.
extern "C" void RenderState__BeginDeferred()
{
    if (gRenderStatesDeferred) return;
    int mode = gRenderStateCache[21].value;
    if ((unsigned)(mode - 10) <= 1) return;
    RenderState__OnBeginDeferred(mode);
    gRenderStatesDeferred = 1;
}

// Ends what RenderState__BeginDeferred started; called before a state changes.
extern "C" void RenderState__Flush()
{
    if (gRenderStatesDeferred) {
        RenderState__OnFlush();
        gRenderStatesDeferred = 0;
    }
    unsigned mode = gRenderStateCache[21].value - 10;
    if (mode <= 1) RenderState__MarkDirty(kRenderState_Color);
    RenderState__OnChanged();
}

// Marks all render states and texture stages dirty.
extern "C" void RenderState__MarkAllDirty()
{
    for (int id = 0; id < kRenderState_Count; id++) RenderState__MarkDirty(id);
    TextureStageState__MarkAllDirty();
}

// Locks a state: changes are ignored until RenderState__Unlock.
extern "C" void RenderState__Lock(int id) { gRenderStateCache[id].locked = 1; }

// Unlocks a state.
extern "C" void RenderState__Unlock(int id) { gRenderStateCache[id].locked = 0; }

// Whether a state is locked.
extern "C" int RenderState__IsLocked(int id) { return gRenderStateCache[id].locked; }

extern "C" void RenderState__SetDefaults()
{
    RenderState__Change(kRenderState_Color, -1);
    RenderState__Change(kRenderState_CullMode, 1);
    RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
    RenderState__Change(kRenderState_Fog, 1);
    RenderState__Change(15, 0);
    RenderState__Change(kRenderState_FogRange, 1);
    RenderState__Change(kRenderState_Unk25, RenderState__FloatToBits(1.0f));
    RenderState__Change(kRenderState_KonstAlpha1, RenderState__FloatToBits(1.0f));
    RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(1.0f));
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Change(kRenderState_DepthWrite, 1);
    RenderState__Change(kRenderState_DepthRangeNear, RenderState__FloatToBits(0.0f));
    RenderState__Change(kRenderState_DepthRangeFar, RenderState__FloatToBits(1.0f));
    RenderState__Change(0, 2);
    RenderState__Change(kRenderState_CullWinding, 1);
    RenderState__Change(kRenderState_DepthFunc, 5);
    RenderState__Change(kRenderState_DepthTest, 1);
    RenderState__Change(27, 0);
    RenderState__Change(28, 0);
    RenderSettings* settings = &gRenderSettings;
    if (settings->useAlphaRef) {
        RenderState__Change(kRenderState_AlphaFunc, 6);
        RenderState__Change(kRenderState_AlphaRef, settings->alphaRef);
        RenderState__Change(kRenderState_AlphaTest, 1);
    } else {
        RenderState__Change(kRenderState_AlphaFunc, 6);
        RenderState__Change(kRenderState_AlphaRef, 0);
        RenderState__Change(kRenderState_AlphaTest, 1);
    }
    RenderState__Change(20, RenderState__FloatToBits(1.0f));
    TextureStageState__ResetAll();
    VertexStream__Disable(kVertexStream_Position);
    VertexStream__Disable(kVertexStream_Normal);
    VertexStream__Disable(kVertexStream_Color);
    VertexStream__SelectTexCoord(1);
    VertexStream__Disable(kVertexStream_TexCoord);
    VertexStream__SelectTexCoord(0);
    VertexStream__Disable(kVertexStream_TexCoord);
}

// Bits of a float, as the value of a render state.
extern "C" int RenderState__FloatToBits(float value)
{
    StateBits bits;
    bits.f = value;
    return bits.i;
}

// Float from the value of a render state.
extern "C" float RenderState__BitsToFloat(int value)
{
    StateBits bits;
    bits.i = value;
    return bits.f;
}

// Packs a colour of 0..1 floats (red, green, blue, alpha) like Gfx__PackColor.
extern "C" int Gfx__PackColorFromFloats(const float* color)
{
    float scale = 255.0f;
    U8 r = (U8)(int)Gfx__Clamp(color[0] * scale, 0.0f, scale);
    U8 g = (U8)(int)Gfx__Clamp(color[1] * scale, 0.0f, scale);
    U8 b = (U8)(int)Gfx__Clamp(color[2] * scale, 0.0f, scale);
    return ((int)Gfx__Clamp(color[3] * scale, 0.0f, scale) << 24) | (b << 16) | (g << 8) | r;
}

// Packs a colour for kRenderState_Color and kRenderState_FogColor: alpha in the top byte, red in the lowest.
extern "C" unsigned Gfx__PackColor(const Color* color)
{
    return (color->a << 24) | (color->b << 16) | (color->g << 8) | color->r;
}

// Unpacks a colour of Gfx__PackColor.
extern "C" void Gfx__UnpackColor(Color* color, unsigned packed)
{
    U8 a = packed >> 24, b = packed >> 16, g = packed >> 8, r = packed;
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
}

// Unpacks a colour to 0..1 floats. Lost in the link, because nothing calls it: the constants are retail's, the code is a guess.
extern "C" void Gfx__Dropped1(float* color, unsigned packed)
{
    int r = packed & 0xFF, g = (packed >> 8) & 0xFF, b = (packed >> 16) & 0xFF, a = packed >> 24;
    color[0] = (float)r / 255.0f;
    color[1] = (float)g / 255.0f;
    color[2] = (float)b / 255.0f;
    color[3] = (float)a / 255.0f;
}

// Called after every change of the cache; does nothing.
extern "C" void RenderState__OnChanged() {}

// Stores the value of a state in the cache.
extern "C" void RenderState__Store(int id, int value)
{
    RenderState* state = &gRenderStateCache[id];
    state->value = value;
    state->dirty = 0;
    RenderState__OnChanged();
}

// Clamps to low..high.
extern "C" float Gfx__Clamp(float value, float low, float high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

// Handler of state 20, a float that is only stored.
extern "C" void RenderState__SetState20(int value) { RenderState__Store(20, value); }
