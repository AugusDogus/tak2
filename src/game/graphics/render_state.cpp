// The render state cache: the last value of every render state, so that only changes reach the hardware. Also packs colours.
#define OWNS_802B18E0
#include "game/functions.h"
#include "game/gfx.h"
#include "math/color.h"

// Engine settings for drawing, up to the members used here.
struct RenderSettings {
    char unk_00[8];
    S32 fog;                     // 0x08, fog is allowed
    char unk_0C[0x30];
    S32 useAlphaRef;             // 0x3C
    U8 alphaRef;                 // 0x40
};

// Float states are stored as their bits.
union FloatBits {
    F32 f;
    S32 i;
};

extern "C" {
extern RenderSettings lbl_803D6BE0;

void fn_802B1C0C(int id);
void fn_802B1C94();
void fn_802B1CE8();
void RenderState__SetDefaults();
int fn_802B1F64(float value);
void fn_802B20BC();
void fn_802B20C0(int id, int value);
float fn_802B20FC(float value, float low, float high);
void fn_802B2120(int value);
void fn_802B2148();
void fn_802B23FC();
void TextureStageState__ResetAll();
}

// Forgets all states and sets the defaults.
extern "C" void fn_802B18E0()
{
    fn_802BA6FC();
    fn_802B2148();
    memset(gRenderStateCache, 0, sizeof(gRenderStateCache));
    fn_802B1CE8();
    RenderState__SetDefaults();
}

// Sets a state (RenderStateId) unless it is locked or already has the value. The handlers store the value in the cache.
// The states without a name here have no effect of their own.
extern "C" void RenderState__Change(int id, int value)
{
    RenderState* state = &gRenderStateCache[id];
    if (state->locked) return;
    if (state->value == value && !state->dirty) return;
    if (lbl_80405848) fn_802B1C94();
    switch (id) {
    case 0: fn_802BB4E8(value); break;
    case kRenderState_CullWinding: fn_802BB510(value); break;
    case kRenderState_BlendMode: RenderState__SetBlendMode(value); break;
    case kRenderState_DepthFunc: fn_802BB464(value); break;
    case kRenderState_DepthTest: fn_802BB490(value); break;
    case kRenderState_CullMode: fn_802BB53C(value); break;
    case kRenderState_Color: fn_802BB568(value); break;
    case 21: fn_802BB37C(value); break;
    case kRenderState_LightsChanged: fn_802BAEFC(); break;
    case kRenderState_Fog:
        if (!lbl_803D6BE0.fog && value == 1) break;
        fn_802BB62C(value);
        if (fn_8029ACA4()) View__ApplyFogEnable((int)fn_8029ACA4(), value == 1);
        break;
    case kRenderState_FogMode: fn_802BB658(value); break;
    case kRenderState_FogColor: fn_802BB6DC(value); break;
    case kRenderState_FogStart: fn_802BB684(value); break;
    case kRenderState_FogEnd: fn_802BB6B0(value); break;
    case kRenderState_FogDensity: fn_802BB708(value); break;
    case kRenderState_FogRange: RenderState__SetFogRange(value); break;
    case kRenderState_AlphaTest: fn_802BB734(value); break;
    case kRenderState_AlphaRef: fn_802BB78C(value); break;
    case kRenderState_AlphaFunc: fn_802BB760(value); break;
    case 20: fn_802B2120(value); break;
    case kRenderState_Lighting: RenderState__SetState23(value); break;
    case kRenderState_DepthWrite: fn_802BB4BC(value); break;
    case kRenderState_DepthRangeNear: RenderState__SetState7(value); break;
    case kRenderState_DepthRangeFar: RenderState__SetState8(value); break;
    case 25: fn_802BB908(value); break;
    case kRenderState_KonstAlpha1: RenderState__SetKonstAlpha1(value); break;
    case 27: fn_802BBA40(value); break;
    case 28: fn_802BBA68(value); break;
    case 29: fn_802BB828(value); break;
    case kRenderState_KonstAlpha0: RenderState__SetKonstAlpha0(value); break;
    case 15: break;
    default: break;
    }
}

// Makes the next change of a state count even if the value is the same. Locked states are left alone.
extern "C" void fn_802B1C0C(int id)
{
    RenderState* state = &gRenderStateCache[id];
    if (!state->locked) state->dirty = 1;
}

// Value of a state.
extern "C" int fn_802B1C34(int id)
{
    RenderState* state = &gRenderStateCache[id];
    return state->value;
}

// Starts drawing with state 21, whose values 10 and 11 need no start. The call it makes is empty on the GameCube.
extern "C" void fn_802B1C4C()
{
    if (lbl_80405848) return;
    int mode = gRenderStateCache[21].value;
    if ((unsigned)(mode - 10) <= 1) return;
    fn_802BA700(mode);
    lbl_80405848 = 1;
}

// Ends what fn_802B1C4C started; called before a state changes.
extern "C" void fn_802B1C94()
{
    if (lbl_80405848) {
        fn_802BA704();
        lbl_80405848 = 0;
    }
    unsigned mode = gRenderStateCache[21].value - 10;
    if (mode <= 1) fn_802B1C0C(kRenderState_Color);
    fn_802B20BC();
}

// Marks all render states and texture stages dirty.
extern "C" void fn_802B1CE8()
{
    for (int id = 0; id < kRenderState_Count; id++) fn_802B1C0C(id);
    fn_802B23FC();
}

// Locks a state: changes are ignored until fn_802B1D44.
extern "C" void fn_802B1D28(int id) { gRenderStateCache[id].locked = 1; }

// Unlocks a state.
extern "C" void fn_802B1D44(int id) { gRenderStateCache[id].locked = 0; }

// Whether a state is locked.
extern "C" int fn_802B1D60(int id) { return gRenderStateCache[id].locked; }

extern "C" void RenderState__SetDefaults()
{
    RenderState__Change(kRenderState_Color, -1);
    RenderState__Change(kRenderState_CullMode, 1);
    RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
    RenderState__Change(kRenderState_Fog, 1);
    RenderState__Change(15, 0);
    RenderState__Change(kRenderState_FogRange, 1);
    RenderState__Change(25, fn_802B1F64(1.0f));
    RenderState__Change(kRenderState_KonstAlpha1, fn_802B1F64(1.0f));
    RenderState__Change(kRenderState_KonstAlpha0, fn_802B1F64(1.0f));
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Change(kRenderState_DepthWrite, 1);
    RenderState__Change(kRenderState_DepthRangeNear, fn_802B1F64(0.0f));
    RenderState__Change(kRenderState_DepthRangeFar, fn_802B1F64(1.0f));
    RenderState__Change(0, 2);
    RenderState__Change(kRenderState_CullWinding, 1);
    RenderState__Change(kRenderState_DepthFunc, 5);
    RenderState__Change(kRenderState_DepthTest, 1);
    RenderState__Change(27, 0);
    RenderState__Change(28, 0);
    RenderSettings* settings = &lbl_803D6BE0;
    if (settings->useAlphaRef) {
        RenderState__Change(kRenderState_AlphaFunc, 6);
        RenderState__Change(kRenderState_AlphaRef, settings->alphaRef);
        RenderState__Change(kRenderState_AlphaTest, 1);
    } else {
        RenderState__Change(kRenderState_AlphaFunc, 6);
        RenderState__Change(kRenderState_AlphaRef, 0);
        RenderState__Change(kRenderState_AlphaTest, 1);
    }
    RenderState__Change(20, fn_802B1F64(1.0f));
    TextureStageState__ResetAll();
    VertexStream__Disable(kVertexStream_Position);
    VertexStream__Disable(kVertexStream_Normal);
    VertexStream__Disable(kVertexStream_Color);
    fn_802B8E64(1);
    VertexStream__Disable(kVertexStream_TexCoord);
    fn_802B8E64(0);
    VertexStream__Disable(kVertexStream_TexCoord);
}

// Bits of a float, as the value of a render state.
extern "C" int fn_802B1F64(float value)
{
    FloatBits bits;
    bits.f = value;
    return bits.i;
}

// Float from the value of a render state.
extern "C" float fn_802B1F78(int value)
{
    FloatBits bits;
    bits.i = value;
    return bits.f;
}

// Packs a colour of 0..1 floats (red, green, blue, alpha) like Gfx__PackColor.
extern "C" int Gfx__PackColorFromFloats(const float* color)
{
    float scale = 255.0f;
    U8 r = (U8)(int)fn_802B20FC(color[0] * scale, 0.0f, scale);
    U8 g = (U8)(int)fn_802B20FC(color[1] * scale, 0.0f, scale);
    U8 b = (U8)(int)fn_802B20FC(color[2] * scale, 0.0f, scale);
    return ((int)fn_802B20FC(color[3] * scale, 0.0f, scale) << 24) | (b << 16) | (g << 8) | r;
}

// Packs a colour for kRenderState_Color and kRenderState_FogColor: alpha in the top byte, red in the lowest.
extern "C" unsigned Gfx__PackColor(const Color* color)
{
    return (color->a << 24) | (color->b << 16) | (color->g << 8) | color->r;
}

// Unpacks a colour of Gfx__PackColor.
extern "C" void fn_802B209C(Color* color, unsigned packed)
{
    U8 a = packed >> 24, b = packed >> 16, g = packed >> 8, r = packed;
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
}

// Called after every change of the cache; does nothing.
extern "C" void fn_802B20BC() {}

// Stores the value of a state in the cache.
extern "C" void fn_802B20C0(int id, int value)
{
    RenderState* state = &gRenderStateCache[id];
    state->value = value;
    state->dirty = 0;
    fn_802B20BC();
}

// Clamps to low..high.
extern "C" float fn_802B20FC(float value, float low, float high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

// Handler of state 20, a float that is only stored.
extern "C" void fn_802B2120(int value) { fn_802B20C0(20, value); }
