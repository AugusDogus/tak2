// Handlers of the render states: each one applies a new value to GX and records it. RenderState__Change calls them.
#include "game/functions.h"
#include "game/gfx.h"
#include "game/gx.h"
#include "game/light.h"
#include "game/camera.h"
#include "game/scene.h"

enum { kNoPrimitive = -1 };

// No code uses the tables without a name in symbols.txt.
// GXPrimitive of the ten primitives of OpenGL, in the order of its constants (GL_POINTS to GL_POLYGON).
static S32 kGXPrimitivesOfGL[] = { GX_POINTS, GX_LINES, GX_LINESTRIP, kNoPrimitive, GX_TRIANGLES, GX_TRIANGLESTRIP, GX_TRIANGLEFAN, GX_QUADS,
                                   kNoPrimitive, kNoPrimitive, 0, 0 };
// GX compare function for each value of DepthFunc and AlphaFunc.
S32 kGXCompareFuncs[] = { GX_NEVER, GX_ALWAYS, GX_EQUAL, GX_NEQUAL, GX_LESS, GX_LEQUAL, GX_GREATER, GX_GEQUAL };
// What to cull for each value of CullWinding and CullMode.
static S32 kGXCullModes[2][3] = { { GX_CULL_BACK, GX_CULL_FRONT, GX_CULL_NONE }, { GX_CULL_FRONT, GX_CULL_BACK, GX_CULL_NONE } };
// GX fog type for each value of FogMode.
S32 kGXFogTypes[] = { GX_FOG_LIN, GX_FOG_EXP, GX_FOG_EXP2, GX_FOG_NONE };

// Far plane in place of the one of the scene or the display.
#define NO_FAR_CLIP 10000.0f

static inline int State(int id) { return RenderState__Get(id); }
static inline float FloatState(int id) { return RenderState__BitsToFloat(RenderState__Get(id)); }

extern "C" void RenderState__SetState21(int value) { RenderState__Store(21, value); }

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
    RenderState__Store(kRenderState_BlendMode, mode);
}

extern "C" void RenderState__SetDepthFunc(int func)
{
    RenderState__Store(kRenderState_DepthFunc, func);
    RenderState__ApplyZMode();
}

extern "C" void RenderState__SetDepthTest(int on)
{
    RenderState__Store(kRenderState_DepthTest, on);
    RenderState__ApplyZMode();
}

extern "C" void RenderState__SetDepthWrite(int on)
{
    RenderState__Store(kRenderState_DepthWrite, on);
    RenderState__ApplyZMode();
}

extern "C" void RenderState__SetState0(int value) { RenderState__Store(0, value); }

extern "C" void RenderState__SetCullWinding(int winding)
{
    RenderState__Store(kRenderState_CullWinding, winding);
    RenderState__ApplyCullMode();
}

extern "C" void RenderState__SetCullMode(int mode)
{
    RenderState__Store(kRenderState_CullMode, mode);
    RenderState__ApplyCullMode();
}

extern "C" void RenderState__SetColor(int color) { RenderState__Store(kRenderState_Color, color); }

// Sets the projection of the scene again, with its far plane (on) or with one at 10000.
extern "C" void RenderState__SetFogRange(int on)
{
    Scene* scene = gSceneMgr.current;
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
    RenderState__Store(kRenderState_FogRange, on);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFog(int on)
{
    RenderState__Store(kRenderState_Fog, on);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogMode(int mode)
{
    RenderState__Store(kRenderState_FogMode, mode);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogStart(int start)
{
    RenderState__Store(kRenderState_FogStart, start);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogEnd(int end)
{
    RenderState__Store(kRenderState_FogEnd, end);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogColor(int color)
{
    RenderState__Store(kRenderState_FogColor, color);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetFogDensity(int density)
{
    RenderState__Store(kRenderState_FogDensity, density);
    RenderState__ApplyFog();
}

extern "C" void RenderState__SetAlphaTest(int on)
{
    RenderState__Store(kRenderState_AlphaTest, on);
    RenderState__ApplyAlphaTest();
}

extern "C" void RenderState__SetAlphaFunc(int func)
{
    RenderState__Store(kRenderState_AlphaFunc, func);
    RenderState__ApplyAlphaTest();
}

extern "C" void RenderState__SetAlphaRef(int ref)
{
    RenderState__Store(kRenderState_AlphaRef, ref);
    RenderState__ApplyAlphaTest();
}

// Lighting stays off while the state is locked at 0 or lighting is switched off as a whole.
extern "C" void RenderState__SetLighting(int on)
{
    if (!LightingEnabled()) on = 0;
    RenderState__Store(kRenderState_Lighting, on);
}

extern "C" void RenderState__SetState29(int value) { RenderState__Store(29, value); }

// The depth range is not used on this console.
extern "C" void RenderState__ApplyDepthRange(float, float) {}

extern "C" void RenderState__SetDepthRangeNear(int nearBits)
{
    float farZ = FloatState(kRenderState_DepthRangeFar);
    RenderState__ApplyDepthRange(RenderState__BitsToFloat(nearBits), farZ);
    RenderState__Store(kRenderState_DepthRangeNear, nearBits);
}

// Records the value as the near one, a mistake of the original.
extern "C" void RenderState__SetDepthRangeFar(int farBits)
{
    float farZ = RenderState__BitsToFloat(farBits);
    RenderState__ApplyDepthRange(FloatState(kRenderState_DepthRangeNear), farZ);
    RenderState__Store(kRenderState_DepthRangeNear, farBits);
}

// A float that nothing reads.
extern "C" void RenderState__SetState25(int bits)
{
    RenderState__BitsToFloat(bits);
    RenderState__Store(kRenderState_Unk25, bits);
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
    RenderState__Store(kRenderState_KonstAlpha1, bits);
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
    RenderState__Store(kRenderState_KonstAlpha0, bits);
}

extern "C" void RenderState__SetState27(int value) { RenderState__Store(27, value); }

extern "C" void RenderState__SetState28(int value) { RenderState__Store(28, value); }

extern "C" void RenderState__ApplyZMode()
{
    int test = State(kRenderState_DepthTest) == 1;
    int write = State(kRenderState_DepthWrite) == 1;
    unsigned index = State(kRenderState_DepthFunc);
    int func;
    if (index <= 7) func = kGXCompareFuncs[index];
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
        type = kGXFogTypes[mode];
        start = FloatState(kRenderState_FogStart);
        end = FloatState(kRenderState_FogEnd);
        nearZ = gDisplay.nearZ;
        if (State(kRenderState_FogRange) == 1) farZ = NO_FAR_CLIP;
        else farZ = gDisplay.farZ;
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
        if (index <= 7) func = kGXCompareFuncs[index];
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
