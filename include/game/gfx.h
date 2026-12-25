#ifndef GAME_GFX_H
#define GAME_GFX_H

#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/color.h"
#include "math/geom.h"
#include "game/check.h"
#include "game/list.h"
#include "game/model.h"                  // RenderEffect, Instance, ProcModel, VertexBufferRef
#include "game/texture.h"

struct _GXFifoObj;
struct Scene;                            // game/camera.h
struct WaterSignal;                      // game/water.h

// GXRenderModeObj of the graphics library: a video mode.
struct _GXRenderModeObj {
    S32 tvMode;
    U16 fbWidth, efbHeight, xfbHeight;   // 0x04
    U16 xOrigin, yOrigin, width, height; // 0x0A, on the screen
    S32 xfbMode;                 // 0x14
    U8 fieldRendering;           // 0x18
    U8 antialias;                // 0x19
    U8 samplePattern[12][2];     // 0x1A
    U8 vfilter[7];               // 0x32
};
SIZE_CHECK(_GXRenderModeObj, 0x3C);
OFFSET_CHECK(_GXRenderModeObj, vfilter, 0x32);

extern "C" {
void* MemAlloc(int size, int align);
int MemFree(void* p);
void MemDebugStub(void* p);
void GXCallDisplayList(void* list, int size);
}

// Render states, the first argument of RenderState__Change (names descriptive).
enum RenderStateId {
    kRenderState_CullWinding = 1,
    kRenderState_CullMode = 2,           // 2: draw both sides
    kRenderState_BlendMode = 3,          // BlendMode
    kRenderState_DepthFunc = 4,
    kRenderState_DepthTest = 5,
    kRenderState_DepthWrite = 6,
    kRenderState_DepthRangeNear = 7,     // float bits
    kRenderState_DepthRangeFar = 8,      // float bits
    kRenderState_Fog = 9,
    kRenderState_FogMode = 10,
    kRenderState_FogColor = 11,
    kRenderState_FogStart = 12,          // float bits
    kRenderState_FogEnd = 13,            // float bits
    kRenderState_FogDensity = 14,        // float bits
    kRenderState_FogRange = 16,          // chooses the far plane for the projection and the fog
    kRenderState_AlphaTest = 17,
    kRenderState_AlphaFunc = 18,
    kRenderState_AlphaRef = 19,
    kRenderState_Color = 22,             // packed material colour
    kRenderState_Lighting = 23,
    kRenderState_LightsChanged = 24,     // loads the hardware lights
    kRenderState_Unk25 = 25,             // float bits, only stored
    kRenderState_KonstAlpha1 = 26,       // float bits
    kRenderState_KonstAlpha0 = 30,       // float bits
    kRenderState_Count = 31
};

// Values of kRenderState_BlendMode (Saturate and FixedAlpha are values of the setting "blend" of the water, the other names
// are descriptive). Any other value blends like kBlend_Alpha.
enum BlendMode {
    kBlend_Alpha = 1,
    kBlend_Multiply = 2,                 // destination colour, zero
    kBlend_Saturate = 3,                 // no blending of its own: like kBlend_Alpha
    kBlend_Off = 6,
    kBlend_FixedAlpha = 7,               // not supported: leaves the blend type undefined, like 9
    kBlend_Add = 8,                      // source alpha, one
    kBlend_MultiplyInverse = 10          // inverse destination colour, zero
};

// One entry of the render state cache (name from its use).
struct RenderState {
    S32 dirty;                   // apply the next value even if it is equal
    S32 value;
    S32 locked;                  // changes are ignored
};
SIZE_CHECK(RenderState, 0x0C);

// Slots of a texture stage, the second argument of TextureStageState__Change (names descriptive).
enum TextureStageSlot {
    kTextureStage_Enabled = 0,
    kTextureStage_Texture = 1,
    kTextureStage_TevMode = 2,
    kTextureStage_WrapS = 3,
    kTextureStage_WrapT = 4,
    kTextureStage_Filter = 5,
    kTextureStage_Count = 7
};

// One entry of the texture stage cache (name from its use).
struct TextureStageState {
    S32 value;
    S32 dirty;
    S32 locked;
};
SIZE_CHECK(TextureStageState, 0x0C);

// The three matrix stacks (names descriptive).
enum MatrixStackId {
    kMatrixStack_Projection = 0,
    kMatrixStack_Model = 1,
    kMatrixStack_Texture = 2,
    kMatrixStack_Count = 3
};

// Stack of 4x4 matrices (name as in the recovered function names).
struct MatrixStack {
    Mtx44* base;
    Mtx44* top;                  // 0x04
    S32* projectionTypes;        // 0x08, GX projection type per level, only for the projection stack
    S32* projectionType;         // 0x0C, the top of projectionTypes
    S32 capacity;                // 0x10
    S32 depth;                   // 0x14
};
SIZE_CHECK(MatrixStack, 0x18);
OFFSET_CHECK(MatrixStack, projectionType, 0x0C);

// Kinds of vertex data, the argument of VertexStream__Enable (names descriptive).
enum VertexStreamKind {
    kVertexStream_Position = 0,
    kVertexStream_Color = 1,
    kVertexStream_Normal = 2,
    kVertexStream_TexCoord = 3           // of the unit selected with VertexStream__SelectTexCoord
};

// VertexStream::type, the type of the components
enum VertexComponent {
    kVertexComponent_U8 = 0,
    kVertexComponent_F32 = 1
};

// What VertexStream__Draw draws, index of the table kGxPrimitives.
enum VertexPrimitive {
    kPrimitive_Lines = 0,
    kPrimitive_LineStrip = 1,
    kPrimitive_LineLoop = 2,             // drawn as a line strip, without the last line
    kPrimitive_Triangles = 3,
    kPrimitive_TriangleStrip = 4,
    kPrimitive_Quads = 5
};

// Array that immediate drawing takes its vertices from (name as in the recovered function names).
struct VertexStream {
    S32 enabled;
    S32 count;                   // components
    S32 type;                    // VertexComponent
    S32 gap;                     // 0x0C, unused bytes between two elements
    S32 stride;                  // 0x10, without the gap
    U8 stride8;                  // 0x14, with the gap, as GXSetArray takes it
    char unk_15[3];
    void* data;                  // 0x18
};
SIZE_CHECK(VertexStream, 0x1C);
OFFSET_CHECK(VertexStream, data, 0x18);

// Texture, texture coordinate and colour channel of a TEV stage.
struct TevOrder {
    S32 coord, map, color;
    int operator==(const TevOrder& o) const { return coord == o.coord && map == o.map && color == o.color; }
};

// Texture coordinate generator.
struct TevGen {
    S32 coord, func, src;        // which coordinate, GXTexGenType, GXTexGenSrc
    U8 norm;                     // 0x0C
    S32 post;                    // 0x10
    int operator==(const TevGen& o) const
    {
        return coord == o.coord && func == o.func && src == o.src && norm == o.norm && post == o.post;
    }
};

// Inputs of the colour or alpha combiner.
struct TevIn {
    S32 a, b, c, d;
    int operator==(const TevIn& o) const { return a == o.a && b == o.b && c == o.c && d == o.d; }
};

// Operation of the colour or alpha combiner.
struct TevOp {
    S32 op, bias, scale;
    U8 clamp;                    // 0x0C
    S32 reg;                     // 0x10
    int operator==(const TevOp& o) const
    {
        return op == o.op && bias == o.bias && scale == o.scale && clamp == o.clamp && reg == o.reg;
    }
};

// The constants that the colour and the alpha combiner take as their konst input.
struct TevKonst {
    S32 color, alpha;
    int operator==(const TevKonst& o) const { return color == o.color && alpha == o.alpha; }
};

// Everything that is set for one TEV stage.
struct TevStage {
    TevOrder order;
    TevGen gen;                  // 0x0C
    TevIn colorIn;               // 0x20
    TevOp colorOp;               // 0x30
    TevIn alphaIn;               // 0x44
    TevOp alphaOp;               // 0x54
    TevKonst konst;              // 0x68
    int operator==(const TevStage& o) const
    {
        return order == o.order && gen == o.gen && colorIn == o.colorIn && colorOp == o.colorOp && alphaIn == o.alphaIn &&
               alphaOp == o.alphaOp && konst == o.konst;
    }
};
SIZE_CHECK(TevStage, 0x70);
OFFSET_CHECK(TevStage, colorIn, 0x20);
OFFSET_CHECK(TevStage, alphaIn, 0x44);
OFFSET_CHECK(TevStage, konst, 0x68);

// TEV setup and the display list that loads it (name as in the recovered function names).
struct TevMaterial {
    char list[0x400];
    TevMaterial* next;           // 0x400
    TevMaterial* prev;           // 0x404
    U8 stageCount;               // 0x408
    U8 texCoordCount;
    U8 channelCount;             // colour channels
    TevStage stages[16];         // 0x40C
    S32 keep;                    // 0xB0C, survives TevMaterialCache__Clear
    S32 unk_B10;
    S32 listSize;                // 0xB14
    int operator==(const TevMaterial& o) const
    {
        if (stageCount != o.stageCount || texCoordCount != o.texCoordCount || channelCount != o.channelCount) return 0;
        for (int i = 0; i < stageCount; i++)
            if (!(stages[i] == o.stages[i])) return 0;
        return unk_B10 == o.unk_B10;
    }
};
SIZE_CHECK(TevMaterial, 0xB18);
OFFSET_CHECK(TevMaterial, next, 0x400);
OFFSET_CHECK(TevMaterial, stageCount, 0x408);
OFFSET_CHECK(TevMaterial, stages, 0x40C);
OFFSET_CHECK(TevMaterial, keep, 0xB0C);
OFFSET_CHECK(TevMaterial, listSize, 0xB14);

enum GfxResetFlag {
    kGfxReset_Channel = 1,
    kGfxReset_Tev = 2,
    kGfxReset_Matrices = 4,
    kGfxReset_Color = 8
};

// CGfxContext::channelMode, the bits of the argument `mode` of Gfx__SetMaterialChannel
enum ChannelMode {
    kChannel_VertexColors = 1,           // otherwise the material colour
    kChannel_Lit = 2
};

// GX state that is cached between draws, and the TEV setups (name descriptive).
class CGfxContext {
public:
    List<TevMaterial> materials; // every setup built so far, the newest first
    TevMaterial* current;        // 0x10, the setup that is loaded
    TevMaterial* textureMaterial;// 0x14, one stage, the texture without a colour
    TevMaterial* colorMaterial;  // 0x18, one stage, the colour in register 2 without a texture
    F32 unk_1C;
    S32 tevLocked;               // 0x20, `current` stays loaded
    S32 channelLocked;           // 0x24
    S32 channelMode;             // 0x28, ChannelMode, -1: unknown
    Color materialColor;         // 0x2C
    S32 channelLights;           // 0x30, lights the channel is set up for
    S32 keepMaterials;           // 0x34, materials built while this is set are never freed
    S32 unk_38;
    char* matrixList;            // 0x3C, display list that selects the matrices
    S32 matrixListSize;
    char* cullFrontList;         // 0x44, GX_CULL_FRONT
    S32 cullFrontListSize;
    char* cullBackList;          // 0x4C, GX_CULL_BACK
    S32 cullBackListSize;
    char* cullNoneList;          // 0x54
    S32 cullNoneListSize;
    char mutex[0x18];            // 0x5C, OSMutex, held while a display list is built

    // Loads a setup unless it is loaded already.
    void Load(TevMaterial* setup)
    {
        if (!tevLocked && current != setup) {
            GXCallDisplayList(setup, setup->listSize);
            current = setup;
        }
    }
};
SIZE_CHECK(CGfxContext, 0x74);
OFFSET_CHECK(CGfxContext, current, 0x10);
OFFSET_CHECK(CGfxContext, tevLocked, 0x20);
OFFSET_CHECK(CGfxContext, materialColor, 0x2C);
OFFSET_CHECK(CGfxContext, keepMaterials, 0x34);
OFFSET_CHECK(CGfxContext, matrixList, 0x3C);
OFFSET_CHECK(CGfxContext, mutex, 0x5C);

// What Gfx__Clear clears.
enum ClearFlag {
    kClear_Color = 1,
    kClear_Depth = 2
};

// Screen size, default view and video settings, starts at gDisplay (name descriptive).
struct DisplayInfo {
    S32 width, height;
    S32 unk_08, unk_0C;
    F32 nearZ, farZ;             // 0x10
    F32 fov;                     // 0x18
    F32 fogStart, fogEnd;        // 0x1C
    S32 fog;                     // 0x24
    Color fogColor;              // 0x28
    S32 fogMode;                 // 0x2C
    F32 fogDensity;              // 0x30
    Color clearColor;            // 0x34
    S32 clearFlags;              // 0x38, ClearFlag
    S32 frame;                   // 0x3C, counts the frames
    S32 unk_40;
    S32 fifoSize;                // 0x44
    char* fifoBuffer;            // 0x48
    _GXFifoObj* fifo;            // 0x4C
    _GXRenderModeObj* mode;      // 0x50
    S32 blurAlpha;               // 0x54, 0: the last frame is not blended in
    U32 blurSize;                // 0x58, eighths of a pixel
};
OFFSET_CHECK(DisplayInfo, nearZ, 0x10);
OFFSET_CHECK(DisplayInfo, fogMode, 0x2C);
OFFSET_CHECK(DisplayInfo, frame, 0x3C);
OFFSET_CHECK(DisplayInfo, fifoSize, 0x44);
OFFSET_CHECK(DisplayInfo, mode, 0x50);
OFFSET_CHECK(DisplayInfo, blurSize, 0x58);

// Line queued for the debug overlay (name from the recovered function name DebugDraw__QueueLine).
struct DebugLine {
    Vec3f from, to;
    Color color;
};
SIZE_CHECK(DebugLine, 0x1C);

// Block of display list memory that lives for one frame (name descriptive).
struct FrameBlock {
    FrameBlock* next;
    FrameBlock* prev;
    char* data;
    U32 size;                    // 0x0C
    U32 used;                    // 0x10
    FrameBlock(unsigned n)
    {
        data = (char*)MemAlloc(n, 32);
        MemDebugStub(data);
        size = n;
        used = 0;
    }
    ~FrameBlock() { MemFree(data); }
    // The next n bytes, 0 if they do not fit.
    char* Alloc(unsigned n)
    {
        if (size - used >= n) {
            char* p = data + used;
            used += n;
            return p;
        }
        return 0;
    }
};
SIZE_CHECK(FrameBlock, 0x14);

// Up to 100 allocations that the GPU may still read (name descriptive).
struct DeferredFrees {
    DeferredFrees* prev;
    DeferredFrees* next;
    void* items[100];
    S32 count;                   // 0x198
    DeferredFrees() { count = 0; }
    ~DeferredFrees() { for (int i = 0; i < count; i++) MemFree(items[i]); }
    // 0 if there is no room.
    int Add(void* p)
    {
        if (count >= 100) return 0;
        items[count] = p;
        count++;
        return 1;
    }
};
SIZE_CHECK(DeferredFrees, 0x19C);
OFFSET_CHECK(DeferredFrees, count, 0x198);

enum { kFrameBlockSize = 0x8000 };

// Memory that belongs to one frame: display lists built for it and allocations to free after it.
struct FrameMemory {
    List<FrameBlock> blocks;
    List<DeferredFrees> frees;   // 0x10
    DeferredFrees* current;      // 0x20, the one that is filled

    FrameMemory() { current = 0; }
    void AddFrees()
    {
        current = new DeferredFrees;
        MemDebugStub(current);
        frees.AddHead(current);
    }
    // Memory that stays valid until the GPU has drawn the frame. Large requests get a block of their own.
    char* Alloc(unsigned n)
    {
        n = (n + 31) & ~31;
        FrameBlock* block = blocks.head;
        char* p = 0;
        if (n > kFrameBlockSize) {
            block = new FrameBlock(n);
            MemDebugStub(block);
            p = block->Alloc(n);
            blocks.AddTail(block);
        }
        while (block && !p) {
            p = block->Alloc(n);
            if (!p) block = block->next;
        }
        if (!p) {
            block = new FrameBlock(kFrameBlockSize);
            MemDebugStub(block);
            p = block->Alloc(n);
            blocks.AddHead(block);
        }
        return p;
    }
    // Frees p when the GPU is done with the frame.
    void Free(void* p)
    {
        if (!current) AddFrees();
        if (!current->Add(p)) {
            AddFrees();
            current->Add(p);
        }
    }
};
SIZE_CHECK(FrameMemory, 0x24);
OFFSET_CHECK(FrameMemory, frees, 0x10);
OFFSET_CHECK(FrameMemory, current, 0x20);

// Render effect (game/model.h) with a name and bounds of its own (name descriptive; its vtable is not in the game).
struct RenderBounds : RenderEffect {
    Vec3f center;                // 0x04
    F32 radius;                  // 0x10
    Aabb box;                    // 0x14
    char name[0x14];             // 0x2C

    virtual ~RenderBounds();
    virtual void GetName(Instance* inst);
    virtual void UpdateBounds(Instance* inst);
    virtual void UpdateBoundsScaled(Instance* inst, float scale);
    virtual void InitBounds(Instance* inst);
    virtual Aabb* GetBox();
};
SIZE_CHECK(RenderBounds, 0x40);
OFFSET_CHECK(RenderBounds, center, 0x04);
OFFSET_CHECK(RenderBounds, radius, 0x10);
OFFSET_CHECK(RenderBounds, box, 0x14);
OFFSET_CHECK(RenderBounds, name, 0x2C);

// Render effect that owns its instance (name as in the recovered function names).
struct RenderNode : RenderBounds {
    Instance* instance;          // 0x40
    InstanceInfo* instanceInfo;  // 0x44

    RenderNode() {}
    RenderNode(const char* name);   // game/inline/render_effect.h
    virtual ~RenderNode();
};
SIZE_CHECK(RenderNode, 0x48);
OFFSET_CHECK(RenderNode, instance, 0x40);

// Refraction trail behind a moving point (the constructor stores this name).
struct WorldSpaceDistortion : RenderNode {
    Vec3f pos, dir;              // 0x48
    F32 attack, hold, decay;     // 0x60, seconds
    char unk_6C[8];
    F32 time;                    // 0x74, in the current phase
    F32 age;                     // 0x78
    F32 level;                   // 0x7C, 0..1
    S32 segments, rings;         // 0x80, segments * (rings + 1) vertices
    F32 scaleY;                  // 0x88, of the disc
    F32 keyRadius;               // 0x8C, where the colour is keyColor; the shift fades out beyond it
    F32 outerRadius;             // 0x90, of the last ring
    WaterSignal* wave;           // 0x94, moves the rings, owned
    F32 phaseScale;              // 0x98, of the phase of each vertex: its radius or its random angle
    S32 randomAngles;            // 0x9C
    S32 looping;                 // 0xA0
    F32* angles;                 // 0xA4
    ProcModel* model;            // 0xA8
    VertexBufferRef* vertices;   // 0xAC
    S32 vertexCount;             // 0xB0
    S32 unk_B4;
    Vec4f innerColor, keyColor, outerColor;     // 0xB8, at the centre, at keyRadius and at the edge
    F32 alphas[3];               // 0xE8
    F32 twist;                   // 0xF4, how far the rings swing, in turns
    F32 twistPeriod;             // 0xF8, 0: they do not swing
    F32 twistPhase;              // 0xFC, radians
    F32 spin;                    // 0x100, constant rotation of the inner rings, in turns
    F32 pull;                    // 0x104, how far the centre is moved against dir
    S32 loopingArg;              // 0x108, argument of the constructor, never read

    WorldSpaceDistortion(const Vec3f* pos, const Vec3f* dir, int segments, int rings, float scaleY, float keyRadius, float radius,
        float attack, float hold, float decay, float phaseScale, int randomPhase, float twist, WaterSignal* wave,
        const Vec4f* color0, const Vec4f* color1, const Vec4f* color2, float twistPeriod, float twistPhase, int looping,
        float spin, float pull);
    virtual ~WorldSpaceDistortion();
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance);
};
SIZE_CHECK(WorldSpaceDistortion, 0x10C);
OFFSET_CHECK(WorldSpaceDistortion, attack, 0x60);
OFFSET_CHECK(WorldSpaceDistortion, time, 0x74);
OFFSET_CHECK(WorldSpaceDistortion, segments, 0x80);
OFFSET_CHECK(WorldSpaceDistortion, wave, 0x94);
OFFSET_CHECK(WorldSpaceDistortion, angles, 0xA4);
OFFSET_CHECK(WorldSpaceDistortion, innerColor, 0xB8);
OFFSET_CHECK(WorldSpaceDistortion, alphas, 0xE8);
OFFSET_CHECK(WorldSpaceDistortion, loopingArg, 0x108);

// Mirror surface: an instance whose texture is drawn from the mirrored view (name from the recovered function names).
struct Reflection {
    Reflection* next;
    Instance* instance;
    U16 texture;                 // 0x08
    Vec3f pos;                   // 0x0C
    Vec3f top, bottom, right, left;      // 0x18, middles of the edges
    Vec3f normal;                // 0x48, plane of the mirror
    F32 dist;                    // 0x54, normal and dist are a Plane
    char unk_58[0x40];
    S32 width, height;           // 0x98, size of the texture
    union {
        U32 id;                  // handle: index in the high half
        struct { U16 index, serial; } part;
    } handle;                    // 0xA0
};
SIZE_CHECK(Reflection, 0xA4);
OFFSET_CHECK(Reflection, pos, 0x0C);
OFFSET_CHECK(Reflection, normal, 0x48);
OFFSET_CHECK(Reflection, width, 0x98);
OFFSET_CHECK(Reflection, handle, 0xA0);

// All reflections (name as in the recovered function names).
class ReflectionMgr {
public:
    Reflection* records;
    GfxSList<Reflection> free;   // 0x04
    GfxSList<Reflection> used;   // 0x10
    U16 serial;                  // 0x1C
    S32 count;                   // 0x20
    S32 enabled;                 // 0x24
    S32 unk_28;
};
SIZE_CHECK(ReflectionMgr, 0x2C);
OFFSET_CHECK(ReflectionMgr, used, 0x10);
OFFSET_CHECK(ReflectionMgr, serial, 0x1C);
OFFSET_CHECK(ReflectionMgr, enabled, 0x24);

// ScreenFade::flags & kScreenFade_KindMask
enum ScreenFadeKind {
    kFadeWhole = 0,
    kFadeFromTop = 1,                    // the top corners change first
    kFadeFromBottom = 2,
    kFadeFromLeft = 3,
    kFadeFromRight = 4,
    kFadeRandom = 5                      // one of the others
};

enum ScreenFadeFlag {
    kScreenFade_KindMask = 7,            // ScreenFadeKind
    kScreenFade_Distort = 0x10,          // with a wave through the picture
    kScreenFade_In = 0x40,               // a fade in: the alpha goes down
    kScreenFade_Covered = 0x80,          // a fade out has ended, its sprite stays
    kScreenFade_SkipStep = 0x100,        // the first step after the start
    kScreenFade_Opaque = 0x200
};

// Fade of the whole screen or of one view between two colours (name from the recovered function names Fade__*).
struct ScreenFade {
    S32 id;                      // view, 0 for the whole screen
    U32 flags;                   // ScreenFadeFlag
    F32 duration;                // 0x08
    F32 time;                    // 0x0C
    Color from, to;              // 0x10
    S32 sprite;                  // 0x18, EffectHandle
    Color* colors;               // 0x1C, of the four corners
    S32 lastTick;                // 0x20
    S32 useGameTime;             // 0x24
};
SIZE_CHECK(ScreenFade, 0x28);
OFFSET_CHECK(ScreenFade, sprite, 0x18);
OFFSET_CHECK(ScreenFade, useGameTime, 0x24);

// Fade of the table behind the default settings, for Fade__StartOutPreset.
struct ScreenFadePreset {
    S32 flags;                   // ScreenFadeFlag
    F32 duration;
    Color from, to;
    S32 additive;
    F32 distortSize, distortAmplitude;
};
SIZE_CHECK(ScreenFadePreset, 0x1C);

enum { kMaxFades = 5 };

// Settings and state of the renderer (name from the recovered function names RenderSettings__*).
struct RenderSettings {
    void* database;              // level database
    S32 lighting;                // 0x04
    S32 fog;                     // 0x08, fog is allowed
    S32 unk_0C;
    S32 alwaysClear;             // 0x10, debug: Gfx__Clear always clears the colour, distortions have a plain colour
    char unk_14[0x14];
    S32 lods;                    // 0x28, 0: always the first level of detail
    U8 forcedLod;                // 0x2C, level + 1, 0 for none
    char unk_2D[0x0F];
    S32 useAlphaRef;             // 0x3C
    U8 alphaRef;                 // 0x40
    char unk_41[7];
    S32 drawTreeBoxes;           // 0x48, debug: draw the boxes of the scene tree
    char unk_4C[4];
    S32 debugShadows;            // 0x50, debug: tint the shadows, draw their frustums and count their triangles
    char unk_54[8];
    S32 projectingTexture;       // 0x5C, between ProjectedTexture__Begin and __End
    U8 frameRetraces;            // 0x60, least number of retraces per frame, also the length of a single step
    char unk_61[3];
    S32 clearScreen;             // 0x64, clear the screen once per frame, also without a scene
    char unk_68[8];
    S32 fadeCount;               // 0x70
    ScreenFade fades[kMaxFades]; // 0x74, the first one covers the whole screen
};
SIZE_CHECK(RenderSettings, 0x13C);
OFFSET_CHECK(RenderSettings, lods, 0x28);
OFFSET_CHECK(RenderSettings, useAlphaRef, 0x3C);
OFFSET_CHECK(RenderSettings, debugShadows, 0x50);
OFFSET_CHECK(RenderSettings, clearScreen, 0x64);
OFFSET_CHECK(RenderSettings, fades, 0x74);

// The defaults of RenderSettings and the presets of the fades.
struct RenderDefaults {
    RenderSettings settings;
    ScreenFadePreset fades[3];   // 0x13C
};
OFFSET_CHECK(RenderDefaults, fades, 0x13C);

// Stages of a frame at which the game can have a function called.
enum FrameHookStage {
    kFrameHook_Begin = 0,
    kFrameHook_BeforeScene = 1,          // for every scene, before its instances
    kFrameHook_AfterScene = 2,           // for every scene, after its shadows and before overlay and particles
    kFrameHook_AfterScenes = 3,
    kFrameHook_AfterSprites = 4,
    kFrameHook_End = 5,
    kFrameHook_Count = 6
};

// Function that is called at a stage of the frame (set by FrameHook__Set).
struct FrameHook {
    S32 enabled;
    GFN(void, func, (void*));
    GP(void) arg;
};
SIZE_CHECK(FrameHook, 0x0C);

// Kinds of blur, rows of the table kBlurLooks.
enum BlurKind {
    kBlur_Cutscene = 1,
    kBlur_Turbo = 2,                     // of the board, and of the flea in flight
    kBlur_None = 3
};

struct BlurEffect {
    S32 kind;                    // BlurKind
    F32 end;                     // game time
    F32 fadeStart;               // 0x08, full strength until then, 0 at the end
    F32 strength;                // 0x0C
    const F32* source;           // 0x10, gives the strength if it is not 0
};
SIZE_CHECK(BlurEffect, 0x14);

// Motion blur of the picture: the last frame is blended into the new one (name as in the recovered function names).
struct DisplayShake {
    BlurEffect effects[4];       // in ascending order of kind; the last is never used
    S32 count;
};
SIZE_CHECK(DisplayShake, 0x54);

// Asked after each frame of a movie, with the context given to MoviePlayer__Play: nonzero stops the movie.
typedef int (*SkipTest)(void* context);
// Gives the text to show for a FileError of the disc drive.
typedef const char* (*DiscErrorText)(unsigned error);

// Movie to play.
struct FmvEntry {
    char path[0x80];
    S32 skippable;               // 0x80, a button ends it
    FmvEntry* prev;              // 0x84
    FmvEntry* next;
};
SIZE_CHECK(FmvEntry, 0x8C);
OFFSET_CHECK(FmvEntry, prev, 0x84);

// Movies waiting to be played (name as in the recovered function names).
class FmvQueue {
public:
    void* player;                // open while a movie plays
    List<FmvEntry> movies;       // 0x04
};
SIZE_CHECK(FmvQueue, 0x14);

extern "C" {
extern CGfxContext* gGfxContext;
extern DisplayInfo gDisplay;                 // the symbol is named after the first member
extern RenderState gRenderStateCache[kRenderState_Count];
extern TextureStageState gTextureStageCache[][kTextureStage_Count];    // per texture stage
extern S32 gRenderStatesDeferred;                         // deferred state changes are pending
extern S32 gCurrentTextureStage;                         // current texture stage
extern RenderSettings gRenderSettings;              // the render settings
extern RenderDefaults gRenderDefaults;
extern FrameHook gFrameHooks[kFrameHook_Count];
extern DisplayShake gDisplayShake;                // the motion blur
extern MatrixStack gMatrixStacks[kMatrixStack_Count];
extern S32 gCurrentMatrixStack;                         // current matrix stack, MatrixStackId
extern S32 gProjectionType;                         // current GX projection type
extern S32 kMatrixStackSizes[kMatrixStack_Count];     // capacity of each matrix stack
extern Mtx44 gIdentityMatrix;                       // identity
extern Mtx33 kQuarterTurnY;                       // rotation by 90 degrees about y
extern Vec3f kUpVector;                       // up, the y axis
extern Mtx44 gViewMatrix;                       // view matrix, world to camera
extern Mtx44 gCameraToWorld;                       // camera to world
extern Mtx44 gInstanceToView;                       // scratch: the matrix of a billboard, model to view of a shadow
extern Mtx44 gProjection;                       // projection of the camera, set by Projection__Set,
extern F32 gProjectionAspect;                         // its aspect ratio,
extern F32 gProjectionNear, gProjectionFar;           // near and far distance
extern F32 gProjectionInvRange;                         // and 1 / (far - near)
extern VertexStream gPositionStream;                // positions
extern VertexStream gColorStream;                // colours
extern VertexStream gNormalStream;                // normals
extern VertexStream gTexCoordStreams[2];             // texture coordinates
extern S32 gTexCoordStream;                         // texture coordinate that VertexStream calls change
extern Vec3f gUnitSquare[4];                    // corners of the unit square
extern Vec2f gUnitSquareCoords[4];                    // their texture coordinates; Gfx__DrawBlur changes them
extern Vec3f gUnitCirclePoints[12];                   // unit circle in the xy plane, in steps of 30 degrees
extern Mtx44 gEnvironmentMatrix;                       // from -1..1 to texture coordinates, for environment maps
extern DebugLine gDebugLines[32];
extern U32 gDebugLineCount;                         // lines queued
extern FrameMemory* gFrameMemory;                // of the frame that is built now
extern ReflectionMgr gReflectionMgr;
}

#endif
