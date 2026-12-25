// Handlers of the render states: each one applies a new value to GX and records it. RenderState__Change calls them.
#define OWNS_802B96B4
#include "game/functions.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/camera.h"

extern "C" {
void MatrixStack__LoadIdentity();
void MatrixStack__Perspective(float fov, float aspect, float nearZ, float farZ);
void MatrixStack__Select(int stack);
void RenderState__ApplyDepthRange(float nearZ, float farZ);
void RenderState__ApplyZMode();
void RenderState__ApplyCullMode();
void RenderState__ApplyFog();
void RenderState__ApplyAlphaTest();
extern S32 lbl_803A961C[8];              // GX compare function for each value of DepthFunc and AlphaFunc
extern S32 lbl_803A9654[4];              // GX fog type for each value of FogMode
}

// Values of the graphics library.
enum { GX_BM_NONE = 0, GX_BM_BLEND = 1 };
enum { GX_BL_ZERO = 0, GX_BL_ONE = 1, GX_BL_DSTCLR = 2, GX_BL_INVDSTCLR = 3, GX_BL_SRCALPHA = 4, GX_BL_INVSRCALPHA = 5 };
enum { GX_LO_NOOP = 5 };
enum { GX_NEVER = 0, GX_ALWAYS = 7 };
enum { GX_AOP_AND = 0 };
enum { GX_CULL_NONE = 0, GX_CULL_FRONT = 1, GX_CULL_BACK = 2 };
enum { GX_FOG_NONE = 0 };
enum { GX_KCOLOR0 = 0, GX_KCOLOR1 = 1 };

// Far plane in place of the one of the scene or the display.
#define NO_FAR_CLIP 10000.0f

static inline int State(int id) { return RenderState__Get(id); }
static inline float FloatState(int id) { return RenderState__BitsToFloat(RenderState__Get(id)); }
static inline void Record(int id, int value) { RenderState__Store(id, (void*)value); }

static inline int LightingEnabled()
{
    if (!State(kRenderState_Lighting) && RenderState__IsLocked(kRenderState_Lighting)) return 0;
    return lbl_803D6BE4[0];
}

extern "C" void RenderState__SetState21(int value) { Record(21, value); }

// Values 7 and 9 pass an uninitialised type.
extern "C" void RenderState__SetBlendMode(int mode)
{
    int type;
    int src = GX_BL_ZERO, dst = GX_BL_ZERO;
    switch (mode) {
    case 7: case 9: break;
    case kBlend_Off: type = GX_BM_NONE; break;
    case kBlend_Multiply: type = GX_BM_BLEND; src = GX_BL_DSTCLR; break;
    case kBlend_Add: type = GX_BM_BLEND; src = GX_BL_SRCALPHA; dst = GX_BL_ONE; break;
    case kBlend_MultiplyInverse: type = GX_BM_BLEND; src = GX_BL_INVDSTCLR; break;
    case kBlend_Alpha:
    default: type = GX_BM_BLEND; src = GX_BL_SRCALPHA; dst = GX_BL_INVSRCALPHA; break;
    }
    GXSetBlendMode(type, src, dst, GX_LO_NOOP);
    Record(kRenderState_BlendMode, mode);
}

extern "C" void RenderState__SetDepthFunc(int func)
{
    Record(kRenderState_DepthFunc, func);
    RenderState__ApplyZMode();
}

extern "C" void RenderState__SetDepthTest(int on)
{
    Record(kRenderState_DepthTest, on);
    RenderState__ApplyZMode();
}

extern "C" void RenderState__SetDepthWrite(int on)
{
    Record(kRenderState_DepthWrite, on);
    RenderState__ApplyZMode();
}

extern "C" void RenderState__SetState0(int value) { Record(0, value); }

extern "C" void RenderState__SetCullWinding(int winding)
{
    Record(kRenderState_CullWinding, winding);
    RenderState__ApplyCullMode();
}

extern "C" void RenderState__SetCullMode(int mode)
{
    Record(kRenderState_CullMode, mode);
    RenderState__ApplyCullMode();
}

extern "C" void RenderState__SetColor(int color) { Record(kRenderState_Color, color); }

// Sets the projection of the scene again, with its far plane (on) or with one at 10000.
extern "C" void RenderState__SetFogRange(int on)
{
    Scene* scene = lbl_803D6A44[0];
    if (!scene) return;
    View* view;
    float farZ;
    if (on) {
        View* v = &scene->view;          // a second variable, for the order of the loads
        farZ = v->farClip;
        view = v;
    } else {
        view = &scene->view;
        farZ = NO_FAR_CLIP;
    }
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__LoadIdentity();
    MatrixStack__Perspective(view->fov, view->aspect, scene->view.nearClip, farZ);
    MatrixStack__Select(kMatrixStack_Model);
    Record(kRenderState_FogRange, on);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFog(int on)
{
    Record(kRenderState_Fog, on);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogMode(int mode)
{
    Record(kRenderState_FogMode, mode);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogStart(int start)
{
    Record(kRenderState_FogStart, start);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogEnd(int end)
{
    Record(kRenderState_FogEnd, end);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogColor(int color)
{
    Record(kRenderState_FogColor, color);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogDensity(int density)
{
    Record(kRenderState_FogDensity, density);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetAlphaTest(int on)
{
    Record(kRenderState_AlphaTest, on);
    RenderState__ApplyAlphaTest();
}

extern "C" void RenderState__SetAlphaFunc(int func)
{
    Record(kRenderState_AlphaFunc, func);
    RenderState__ApplyAlphaTest();
}

extern "C" void RenderState__SetAlphaRef(int ref)
{
    Record(kRenderState_AlphaRef, ref);
    RenderState__ApplyAlphaTest();
}

// Lighting stays off while the state is locked at 0 or lighting is switched off as a whole.
extern "C" void RenderState__SetState23(int on)
{
    if (!LightingEnabled()) on = 0;
    Record(kRenderState_Lighting, on);
}

extern "C" void RenderState__SetState29(int value) { Record(29, value); }

// The depth range is not used on this console.
extern "C" void RenderState__ApplyDepthRange(float, float) {}

extern "C" void RenderState__SetState7(int nearBits)
{
    float farZ = FloatState(kRenderState_DepthRangeFar);
    RenderState__ApplyDepthRange(RenderState__BitsToFloat(nearBits), farZ);
    Record(kRenderState_DepthRangeNear, nearBits);
}

// Records the value as the near one, a mistake of the original.
extern "C" void RenderState__SetState8(int farBits)
{
    float farZ = RenderState__BitsToFloat(farBits);
    RenderState__ApplyDepthRange(FloatState(kRenderState_DepthRangeNear), farZ);
    Record(kRenderState_DepthRangeNear, farBits);
}

// The state is a float that nothing uses here.
extern "C" void RenderState__SetState25(int bits)
{
    RenderState__BitsToFloat(bits);
    Record(25, bits);
}

// Constant colour 1 of the TEV: white with this alpha, 0..1.
extern "C" void RenderState__SetKonstAlpha1(int bits)
{
    Color c;
    c.r = 255;
    c.g = 255;
    c.b = 255;
    c.a = (int)(RenderState__BitsToFloat(bits) * 255.0f);
    GXSetTevKColor(GX_KCOLOR1, c);
    Record(kRenderState_KonstAlpha1, bits);
}

// Constant colour 0 of the TEV: white with this alpha, 0..1.
extern "C" void RenderState__SetKonstAlpha0(int bits)
{
    Color c;
    c.r = 255;
    c.g = 255;
    c.b = 255;
    c.a = (int)(RenderState__BitsToFloat(bits) * 255.0f);
    GXSetTevKColor(GX_KCOLOR0, c);
    Record(kRenderState_KonstAlpha0, bits);
}

extern "C" void RenderState__SetState27(int value) { Record(27, value); }

extern "C" void RenderState__SetState28(int value) { Record(28, value); }

extern "C" void RenderState__ApplyZMode()
{
    int test = State(kRenderState_DepthTest) == 1;
    int write = State(kRenderState_DepthWrite) == 1;
    unsigned index = State(kRenderState_DepthFunc);
    int func;
    if (index <= 7) func = lbl_803A961C[index];
    else func = GX_NEVER;
    GXSetZMode(test, func, write);
}

// CullMode 0 and 1 cull opposite sides, CullWinding exchanges them, CullMode 2 draws both sides.
extern "C" void RenderState__ApplyCullMode()
{
    int cull, winding;
    switch (State(kRenderState_CullMode)) {
    case 0:
        winding = State(kRenderState_CullWinding);
        cull = GX_CULL_BACK;
        if (!winding) cull = GX_CULL_FRONT;
        break;
    case 1:
        winding = State(kRenderState_CullWinding);
        cull = GX_CULL_FRONT;
        if (!winding) cull = GX_CULL_BACK;
        break;
    case 2:
        cull = GX_CULL_NONE;
        break;
    default:
        cull = GX_CULL_BACK;
        break;
    }
    CGfxContext* gfx = gGfxContext;
    switch (cull) {
    case GX_CULL_FRONT: GXCallDisplayList(gfx->cullFrontList, gfx->cullFrontListSize); break;
    case GX_CULL_BACK: GXCallDisplayList(gfx->cullBackList, gfx->cullBackListSize); break;
    case GX_CULL_NONE:
    default: GXCallDisplayList(gfx->cullNoneList, gfx->cullNoneListSize); break;
    }
}

// FogRange works the other way round than in RenderState__SetFogRange: 10000 is the far plane while it is 1.
extern "C" void RenderState__ApplyFog()
{
    float start, end, nearZ, farZ;
    nearZ = farZ = start = end = 0.0f;
    int type;
    unsigned mode;
    if (State(kRenderState_Fog) == 1 && (mode = State(kRenderState_FogMode)) <= 3) {
        type = lbl_803A9654[mode];
        start = FloatState(kRenderState_FogStart);
        end = FloatState(kRenderState_FogEnd);
        nearZ = gScreenWidth.nearZ;
        if (State(kRenderState_FogRange) == 1) farZ = NO_FAR_CLIP;
        else farZ = gScreenWidth.farZ;
    } else {
        type = GX_FOG_NONE;
    }
    Color c;
    Gfx__UnpackColor(&c, State(kRenderState_FogColor));
    Color opaque;
    opaque.r = c.r;
    opaque.g = c.g;
    opaque.b = c.b;
    opaque.a = 255;
    GXSetFog(type, start, end, nearZ, farZ, opaque);
}

// The depth test comes before the texture lookup unless the alpha test may drop the pixel.
extern "C" void RenderState__ApplyAlphaTest()
{
    if (State(kRenderState_AlphaTest) == 1) {
        unsigned index = State(kRenderState_AlphaFunc);
        int func;
        if (index <= 7) func = lbl_803A961C[index];
        else func = GX_ALWAYS;
        int value = State(kRenderState_AlphaRef);
        if (value < 0) value = 0;
        else if (value > 255) value = 255;
        U8 ref = value;
        GXSetZCompLoc(0);
        GXSetAlphaCompare(func, ref, GX_AOP_AND, GX_ALWAYS, 0);
    } else {
        GXSetZCompLoc(1);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    }
}
