// Drawing from plain vertex arrays: which arrays are on, where they are, and the draw call itself.
#define OWNS_802B81D8
#include "game/functions.h"
#include "game/gfx.h"
#include "game/light.h"

// From the GX library.
enum {
    GX_VTXFMT0 = 0,
    GX_INDEX16 = 3,
    GX_VA_POS = 9,
    GX_VA_NRM = 10,
    GX_VA_CLR0 = 11,
    GX_VA_TEX0 = 13
};

// VertexStream::type
enum VertexComponent {
    kVertexComponent_U8 = 0,
    kVertexComponent_F32 = 1
};

// Material that is built for one draw call, laid out like Material.
struct DrawMaterial {
    S32 color;
    U8 count;
    U8 unk_05;
    MaterialStage stages[6];
};

union GxPipe {
    U8 u8;
    U16 u16;
    U32 u32;
    F32 f32;
};

extern "C" {
// Write-gather pipe. As a symbol, not as a constant pointer: the address is loaded in another way.
extern volatile GxPipe GXWGFifo[];
__asm__(".set GXWGFifo,0xCC008000");
extern S32 lbl_803A9588[];              // GXPrimitive per primitive type

int VertexStream__GetComponentSize(int type);
}

inline void CGfxContext::Load(TevMaterial* t)
{
    if (!tevLocked && current != t) {
        GXCallDisplayList(t, t->listSize);
        current = t;
    }
}

static inline void PositionIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void NormalIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void ColorIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void TexCoordIndex(U16 i) { GXWGFifo[0].u16 = i; }

extern "C" {
// Does nothing.
int fn_802B8D50() {}

// Bytes per component.
int VertexStream__GetComponentSize(int type)
{
    switch (type) {
    case kVertexComponent_F32: return 4;
    case kVertexComponent_U8: return 1;
    }
    return 0;
}

void VertexStream__Enable(int kind)
{
    switch (kind) {
    case kVertexStream_Position: lbl_803A94FC.enabled = 1; break;
    case kVertexStream_Color: lbl_803A9518.enabled = 1; break;
    case kVertexStream_Normal: lbl_803A9534.enabled = 1; break;
    case kVertexStream_TexCoord: lbl_803A9550[lbl_804058D4].enabled = 1; break;
    }
}

void VertexStream__Disable(int kind)
{
    switch (kind) {
    case kVertexStream_Position: lbl_803A94FC.enabled = 0; break;
    case kVertexStream_Color: lbl_803A9518.enabled = 0; break;
    case kVertexStream_Normal: lbl_803A9534.enabled = 0; break;
    case kVertexStream_TexCoord: lbl_803A9550[lbl_804058D4].enabled = 0; break;
    }
}

// Selects the texture coordinate (0 or 1) that the other calls change.
void VertexStream__SelectTexCoord(int unit) { lbl_804058D4 = unit; }

// `count` components of `type` (VertexComponent) per vertex, `gap` unused bytes between the vertices.
void VertexStream__SetPositionArray(int count, int type, int gap, void* data)
{
    VertexStream* stream = &lbl_803A94FC;
    stream->count = count;
    stream->type = type;
    stream->data = data;
    stream->frac = gap;
    stream->stride = count * VertexStream__GetComponentSize(type);
    stream->stride8 = (U8)stream->stride + gap;
    GXSetArray(GX_VA_POS, stream->data, stream->stride8);
}

// Sets the colours, not the normals.
void VertexStream__SetNormalArray(int count, int type, int gap, void* data)
{
    VertexStream* stream = &lbl_803A9518;
    stream->count = count;
    stream->type = type;
    stream->data = data;
    stream->frac = gap;
    stream->stride = count * VertexStream__GetComponentSize(type);
    stream->stride8 = (U8)stream->stride + gap;
    GXSetArray(GX_VA_CLR0, stream->data, stream->stride8);
}

void VertexStream__SetTexCoordArray(int count, int type, int gap, void* data)
{
    int unit = lbl_804058D4;
    lbl_803A9550[unit].count = count;
    lbl_803A9550[unit].type = type;
    lbl_803A9550[unit].frac = gap;
    lbl_803A9550[unit].data = data;
    lbl_803A9550[unit].stride = count * VertexStream__GetComponentSize(type);
    lbl_803A9550[unit].stride8 = (U8)lbl_803A9550[unit].stride + gap;
    GXSetArray(unit + GX_VA_TEX0, lbl_803A9550[unit].data, lbl_803A9550[unit].stride8);
}

// Draws `count` vertices from number `first` on, with the enabled arrays and the textures of the first two texture stages.
void VertexStream__Draw(int primitive, int first, int count)
{
    enum { kColor = 1, kNormal = 2, kTexCoord0 = 4, kTexCoord1 = 8 };
    int arrays = 0;
    DrawMaterial material;
    material.count = 0;
    int i;
    for (i = 0; i <= 1; i++) {
        int on = TextureStageState__Get(i, kTextureStage_Enabled);
        if (lbl_803A9550[i].enabled && on == 1) {
            material.count++;
            material.stages[i].texture = TextureStageState__Get(i, kTextureStage_Texture);
            material.stages[i].tevMode = TextureStageState__Get(i, kTextureStage_TevMode);
            material.stages[i].flags = 0;
        }
    }
    TevMaterial* tev = (TevMaterial*)TevMaterialCache__Get(gGfxContext, &material, 0, 0);
    int channelMode = 0;                // CGfxContext::channelMode
    RenderState__Change(kRenderState_CullMode, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    if (RenderState__Get(kRenderState_Lighting) == 1 && lbl_80406060 && lbl_803A9534.enabled) channelMode = 2;
    Color color;
    if (lbl_803A9518.enabled) {
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        arrays |= kColor;
        color.r = 255;
        color.g = 255;
        color.b = 255;
        color.a = 255;
        channelMode |= 1;
    } else {
        Color c;
        Gfx__UnpackColor(&c, RenderState__Get(kRenderState_Color));
        color.r = c.r;
        color.g = c.g;
        color.b = c.b;
        color.a = c.a;
    }
    Gfx__SetMaterialChannel(gGfxContext, channelMode, &color);
    if (lbl_803A9534.enabled) {
        arrays |= kNormal;
        GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
    }
    for (i = 0; i <= 1; i++) {
        int on = TextureStageState__Get(i, kTextureStage_Enabled);
        if (lbl_803A9550[i].enabled && on == 1) {
            GXSetVtxDesc(i + GX_VA_TEX0, GX_INDEX16);
            arrays |= kTexCoord0 << i;
        }
    }
    GXFlush();
    int unit;
    for (i = 0, unit = 0; i <= 1; i++) {
        int on = TextureStageState__Get(i, kTextureStage_Enabled);
        if (lbl_803A9550[i].enabled && on == 1) {
            U16 texture = TextureStageState__Get(i, kTextureStage_Texture);
            U16 wrapS = TextureStageState__Get(i, kTextureStage_WrapS);
            U16 wrapT = TextureStageState__Get(i, kTextureStage_WrapT);
            TexBind__SetWrap(texture, wrapS, wrapT, 0);
            U16 filter = TextureStageState__Get(i, kTextureStage_Filter);
            TexBind__SetFilter(texture, filter, 0);
            unit = TexBind__Bind(texture, unit, i);
        }
    }
    gGfxContext->Load(tev);
    GXBegin(lbl_803A9588[primitive], GX_VTXFMT0, count);
    switch (arrays) {
    case 0:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i);
        }
        break;
    case kColor:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); ColorIndex(i);
        }
        break;
    case kNormal:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); NormalIndex(i);
        }
        break;
    case kNormal | kColor:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); NormalIndex(i); ColorIndex(i);
        }
        break;
    case kTexCoord0:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord0 | kColor:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); ColorIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord0 | kNormal:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); NormalIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord0 | kNormal | kColor:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); NormalIndex(i); ColorIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord1 | kTexCoord0:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); TexCoordIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord1 | kTexCoord0 | kColor:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); ColorIndex(i); TexCoordIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord1 | kTexCoord0 | kNormal:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); NormalIndex(i); TexCoordIndex(i); TexCoordIndex(i);
        }
        break;
    case kTexCoord1 | kTexCoord0 | kNormal | kColor:
        for (int i = first; i < count + first; i++) {
            PositionIndex(i); NormalIndex(i); ColorIndex(i); TexCoordIndex(i); TexCoordIndex(i);
        }
        break;
    }
    GXFlush();
}
}
