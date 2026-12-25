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

struct _GXRenderModeObj;
struct _GXFifoObj;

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
    kRenderState_KonstAlpha1 = 26,       // float bits
    kRenderState_KonstAlpha0 = 30,       // float bits
    kRenderState_Count = 31
};

// Values of kRenderState_BlendMode (names descriptive).
enum BlendMode {
    kBlend_Alpha = 1,
    kBlend_Multiply = 2,                 // destination colour, zero
    kBlend_Off = 6,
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

// Array that immediate drawing takes its vertices from (name as in the recovered function names).
struct VertexStream {
    S32 enabled;
    S32 count;                   // components
    S32 type;                    // GX component type
    S32 frac;
    S32 stride;                  // 0x10
    U8 stride8;                  // 0x14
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
    S32 type, src, mtx;
    U8 norm;                     // 0x0C
    S32 post;                    // 0x10
    int operator==(const TevGen& o) const
    {
        return type == o.type && src == o.src && mtx == o.mtx && norm == o.norm && post == o.post;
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

// Colour swap tables.
struct TevSwap {
    S32 ras, tex;
    int operator==(const TevSwap& o) const { return ras == o.ras && tex == o.tex; }
};

// Everything that is set for one TEV stage.
struct TevStage {
    TevOrder order;
    TevGen gen;                  // 0x0C
    TevIn colorIn;               // 0x20
    TevOp colorOp;               // 0x30
    TevIn alphaIn;               // 0x44
    TevOp alphaOp;               // 0x54
    TevSwap swap;                // 0x68
    int operator==(const TevStage& o) const
    {
        return order == o.order && gen == o.gen && colorIn == o.colorIn && colorOp == o.colorOp && alphaIn == o.alphaIn &&
               alphaOp == o.alphaOp && swap == o.swap;
    }
};
SIZE_CHECK(TevStage, 0x70);
OFFSET_CHECK(TevStage, colorIn, 0x20);
OFFSET_CHECK(TevStage, alphaIn, 0x44);
OFFSET_CHECK(TevStage, swap, 0x68);

// TEV setup and the display list that loads it (name as in the recovered function names).
struct TevMaterial {
    char list[0x400];
    TevMaterial* next;           // 0x400
    TevMaterial* prev;           // 0x404
    U8 stageCount;               // 0x408
    U8 channelCount;
    U8 textureCount;
    TevStage stages[16];         // 0x40C
    S32 keep;                    // 0xB0C, survives TevMaterialCache__Clear
    S32 unk_B10;
    S32 listSize;                // 0xB14
    int operator==(const TevMaterial& o) const
    {
        if (stageCount != o.stageCount || channelCount != o.channelCount || textureCount != o.textureCount) return 0;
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

// GX state that is cached between draws, and the TEV setups (name descriptive).
class CGfxContext {
public:
    List<TevMaterial> materials; // every setup built so far, the newest first
    TevMaterial* current;        // 0x10, the setup that is loaded
    TevMaterial* colorMaterial;  // 0x14, one stage, vertex colour only
    TevMaterial* textureMaterial;// 0x18, one stage, texture only
    F32 unk_1C;
    S32 tevLocked;               // 0x20, `current` stays loaded
    S32 channelLocked;           // 0x24
    S32 channelMode;             // 0x28, bit 0: vertex colours, bit 1: lighting; -1: unknown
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

    void Load(TevMaterial* t);
};
SIZE_CHECK(CGfxContext, 0x74);
OFFSET_CHECK(CGfxContext, current, 0x10);
OFFSET_CHECK(CGfxContext, tevLocked, 0x20);
OFFSET_CHECK(CGfxContext, materialColor, 0x2C);
OFFSET_CHECK(CGfxContext, keepMaterials, 0x34);
OFFSET_CHECK(CGfxContext, matrixList, 0x3C);
OFFSET_CHECK(CGfxContext, mutex, 0x5C);

// Screen size, default view and video settings, starts at gScreenWidth (name descriptive).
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
    S32 unk_34;
    S32 flags;                   // 0x38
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
};
SIZE_CHECK(FrameBlock, 0x14);

// Up to 100 allocations that the GPU may still read (name descriptive).
struct DeferredFrees {
    DeferredFrees* prev;
    DeferredFrees* next;
    void* items[100];
    S32 count;                   // 0x198
    DeferredFrees() { count = 0; }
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

// Memory that belongs to one frame: display lists built for it and allocations to free after it.
struct FrameMemory {
    List<FrameBlock> blocks;
    List<DeferredFrees> frees;        // 0x10
    DeferredFrees* current;              // 0x20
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
    F32 unk_88, unk_8C, unk_90;
    void* curve;                 // 0x94
    F32 unk_98;
    S32 randomAngles;            // 0x9C
    S32 looping;                 // 0xA0
    F32* angles;                 // 0xA4
    ProcModel* model;            // 0xA8
    VertexBufferRef* vertices;   // 0xAC
    S32 vertexCount;             // 0xB0
    S32 unk_B4;
    Vec4f colors[3];             // 0xB8
    F32 alphas[3];               // 0xE8
    F32 unk_F4, unk_F8, unk_FC, unk_100, unk_104;
    S32 unk_108;

    virtual ~WorldSpaceDistortion();
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance);
};
SIZE_CHECK(WorldSpaceDistortion, 0x10C);
OFFSET_CHECK(WorldSpaceDistortion, attack, 0x60);
OFFSET_CHECK(WorldSpaceDistortion, time, 0x74);
OFFSET_CHECK(WorldSpaceDistortion, segments, 0x80);
OFFSET_CHECK(WorldSpaceDistortion, curve, 0x94);
OFFSET_CHECK(WorldSpaceDistortion, angles, 0xA4);
OFFSET_CHECK(WorldSpaceDistortion, colors, 0xB8);
OFFSET_CHECK(WorldSpaceDistortion, alphas, 0xE8);

// Mirror surface: an instance whose texture is drawn from the mirrored view (name from the recovered function names).
struct Reflection {
    Reflection* next;
    Instance* instance;
    U16 texture;                 // 0x08
    Vec3f pos;                   // 0x0C
    Vec3f bottom, top, left, right;      // 0x18, middles of the edges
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

enum ScreenFadeFlag {
    kScreenFade_KindMask = 7,            // 5: pick one of 0..4
    kScreenFade_InvertAlpha = 0x40,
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

// Movie to play.
struct FmvEntry {
    char path[0x80];
    S32 flags;                   // 0x80
    FmvEntry* prev;              // 0x84
    FmvEntry* next;
};
SIZE_CHECK(FmvEntry, 0x8C);
OFFSET_CHECK(FmvEntry, prev, 0x84);

// Movies waiting to be played (name as in the recovered function names).
class FmvQueue {
public:
    void* player;                // open while a movie plays
    List<FmvEntry> movies;    // 0x04
};
SIZE_CHECK(FmvQueue, 0x14);

extern "C" {
extern CGfxContext* gGfxContext;
extern DisplayInfo gScreenWidth;                 // the symbol is named after the first member
extern RenderState gRenderStateCache[kRenderState_Count];
extern TextureStageState lbl_803DABB8[][kTextureStage_Count];    // per texture stage
extern S32 lbl_80405848;                         // deferred state changes are pending
extern S32 lbl_80405858;                         // current texture stage
extern MatrixStack lbl_803DAF58[kMatrixStack_Count];
extern S32 lbl_804058D8;                         // current matrix stack, MatrixStackId
extern S32 lbl_804060B8;                         // current GX projection type
extern S32 lbl_803A95B0[kMatrixStack_Count];     // capacity of each matrix stack
extern Mtx44 lbl_803D5FB8;                       // view matrix
extern VertexStream lbl_803A94FC;                // positions
extern VertexStream lbl_803A9518;                // colours
extern VertexStream lbl_803A9534;                // normals
extern VertexStream lbl_803A9550[2];             // texture coordinates
extern S32 lbl_804058D4;                         // texture coordinate that VertexStream calls change
extern DebugLine lbl_803DA6B4[32];
extern U32 lbl_804058BC;                         // lines queued
extern FrameMemory* lbl_8040586C;                // of the frame that is built now
extern ReflectionMgr lbl_803D6F58;
}

#endif
