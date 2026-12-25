// Drawing from plain vertex arrays: which arrays are on, where they are, and the draw call itself.
#include "game/functions.h"
#include "game/gfx.h"
#include "game/gx.h"
#include "game/light.h"

// Material that is built for one draw call, laid out like Material.
struct DrawMaterial {
    S32 color;
    U8 count;
    U8 unk_05;
    MaterialStage stages[6];
};

VertexStream gPositionStream = { 0 };
VertexStream gColorStream = { 0 };
VertexStream gNormalStream = { 0 };
VertexStream gTexCoordStreams[2] = { { 0 } };
S32 gTexCoordStream = 0;                       // texture coordinate that VertexStream calls change
// GXPrimitive of each VertexPrimitive.
S32 kGxPrimitives[] = { GX_LINES, GX_LINESTRIP, GX_LINESTRIP, GX_TRIANGLES, GX_TRIANGLESTRIP, GX_QUADS };
static S32 kPositionMatrixIds[] = { GX_PNMTX0, GX_PNMTX1, GX_PNMTX2, GX_PNMTX3 };      // no code uses it

static inline void PositionIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void NormalIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void ColorIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void TexCoordIndex(U16 i) { GXWGFifo[0].u16 = i; }

extern "C" {
// Called after a scene is drawn; does nothing.
void VertexStream__OnSceneDrawn() {}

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
    case kVertexStream_Position: gPositionStream.enabled = 1; break;
    case kVertexStream_Color: gColorStream.enabled = 1; break;
    case kVertexStream_Normal: gNormalStream.enabled = 1; break;
    case kVertexStream_TexCoord: gTexCoordStreams[gTexCoordStream].enabled = 1; break;
    }
}

void VertexStream__Disable(int kind)
{
    switch (kind) {
    case kVertexStream_Position: gPositionStream.enabled = 0; break;
    case kVertexStream_Color: gColorStream.enabled = 0; break;
    case kVertexStream_Normal: gNormalStream.enabled = 0; break;
    case kVertexStream_TexCoord: gTexCoordStreams[gTexCoordStream].enabled = 0; break;
    }
}

// Selects the texture coordinate (0 or 1) that the other calls change.
void VertexStream__SelectTexCoord(int unit) { gTexCoordStream = unit; }

// `count` components of `type` (VertexComponent) per vertex, `gap` unused bytes between the vertices.
void VertexStream__SetPositionArray(int count, int type, int gap, void* data)
{
    VertexStream* stream = &gPositionStream;
    stream->count = count;
    stream->type = type;
    stream->data = data;
    stream->gap = gap;
    stream->stride = count * VertexStream__GetComponentSize(type);
    stream->stride8 = (U8)stream->stride + gap;
    GXSetArray(GX_VA_POS, stream->data, stream->stride8);
}

// Sets the colours, not the normals.
void VertexStream__SetColorArray(int count, int type, int gap, void* data)
{
    VertexStream* stream = &gColorStream;
    stream->count = count;
    stream->type = type;
    stream->data = data;
    stream->gap = gap;
    stream->stride = count * VertexStream__GetComponentSize(type);
    stream->stride8 = (U8)stream->stride + gap;
    GXSetArray(GX_VA_CLR0, stream->data, stream->stride8);
}

void VertexStream__SetTexCoordArray(int count, int type, int gap, void* data)
{
    int unit = gTexCoordStream;
    gTexCoordStreams[unit].count = count;
    gTexCoordStreams[unit].type = type;
    gTexCoordStreams[unit].gap = gap;
    gTexCoordStreams[unit].data = data;
    gTexCoordStreams[unit].stride = count * VertexStream__GetComponentSize(type);
    gTexCoordStreams[unit].stride8 = (U8)gTexCoordStreams[unit].stride + gap;
    GXSetArray(unit + GX_VA_TEX0, gTexCoordStreams[unit].data, gTexCoordStreams[unit].stride8);
}

// Draws `count` vertices as VertexPrimitive `primitive` from number `first` on, with the enabled arrays and the textures of the first two texture stages.
void VertexStream__Draw(int primitive, int first, int count)
{
    enum { kColor = 1, kNormal = 2, kTexCoord0 = 4, kTexCoord1 = 8 };
    int arrays = 0;
    DrawMaterial material;
    material.count = 0;
    int i;
    for (i = 0; i <= 1; i++) {
        int on = TextureStageState__Get(i, kTextureStage_Enabled);
        if (gTexCoordStreams[i].enabled && on == 1) {
            material.count++;
            material.stages[i].texture = TextureStageState__Get(i, kTextureStage_Texture);
            material.stages[i].tevMode = TextureStageState__Get(i, kTextureStage_TevMode);
            material.stages[i].flags = 0;
        }
    }
    TevMaterial* tev = TevMaterialCache__Get(gGfxContext, (Material*)&material, 0, 0);
    int channelMode = 0;
    RenderState__Change(kRenderState_CullMode, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    if (RenderState__Get(kRenderState_Lighting) == 1 && gHwLightMask && gNormalStream.enabled) channelMode = kChannel_Lit;
    Color color;
    if (gColorStream.enabled) {
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        arrays |= kColor;
        color.r = 255;
        color.g = 255;
        color.b = 255;
        color.a = 255;
        channelMode |= kChannel_VertexColors;
    } else {
        Color c;
        Gfx__UnpackColor(&c, RenderState__Get(kRenderState_Color));
        color.r = c.r;
        color.g = c.g;
        color.b = c.b;
        color.a = c.a;
    }
    Gfx__SetMaterialChannel(gGfxContext, channelMode, &color);
    if (gNormalStream.enabled) {
        arrays |= kNormal;
        GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
    }
    for (i = 0; i <= 1; i++) {
        int on = TextureStageState__Get(i, kTextureStage_Enabled);
        if (gTexCoordStreams[i].enabled && on == 1) {
            GXSetVtxDesc(i + GX_VA_TEX0, GX_INDEX16);
            arrays |= kTexCoord0 << i;
        }
    }
    GXFlush();
    int unit;
    for (i = 0, unit = 0; i <= 1; i++) {
        int on = TextureStageState__Get(i, kTextureStage_Enabled);
        if (gTexCoordStreams[i].enabled && on == 1) {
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
    GXBegin(kGxPrimitives[primitive], GX_VTXFMT0, count);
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
