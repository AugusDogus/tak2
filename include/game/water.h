#ifndef GAME_WATER_H
#define GAME_WATER_H

// Water surfaces (gWater), water pools (gSplashes) and the leaf system.
#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/color.h"
#include "math/clip_rect.h"
#include "math/geom.h"
#include "game/check.h"
#include "game/gfx.h"
#include "game/list.h"
#include "game/model.h"
#include "game/ring.h"
#include "game/texture.h"

class CActor;
class Path;
struct SpriteEffect;              // game/effect.h
struct WaterMesh;
struct WaterPool;
struct WaterSignal;

// VertexBufferRef as a member of a water object: these are built and destroyed by calls.
struct WaterVertices : VertexBufferRef {
    WaterVertices();             // 0x802C0BCC
    ~WaterVertices();            // 0x802C0BD8
};
SIZE_CHECK(WaterVertices, 0x04);

// Nearest hit of a segment with a water surface. Water__CastSegmentPools fills in only `pos`.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    WaterMesh* mesh;             // 0x18
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

// Water surfaces: grids of cells that are animated by signals.

// WaterSignal::type (the names are the values of the setting "Type")
enum WaterSignalType {
    kWaterSignal_None = 0,
    kWaterSignal_Sin = 1,
    kWaterSignal_Cos = 2,
    kWaterSignal_Noise = 3,
    kWaterSignal_FastNoise = 4,          // nearest entry of the table
    kWaterSignal_FastSmoothNoise = 5     // interpolated
};

// One period of noise, -1..1 (name descriptive).
struct NoiseTable {
    F32* values;
    F32 last;                    // index of the last value
    NoiseTable() { values = 0; }
    ~NoiseTable();               // 0x802EA61C
};
SIZE_CHECK(NoiseTable, 0x08);

extern "C" void DistortionWave__Init(WaterSignal* signal, int type, float freq, float amp);

// Wave over time (name from the settings xSignal, ySignal, uSignal and vSignal).
struct WaterSignal {
    S32 type;                    // WaterSignalType
    F32 freq;
    F32 amp;
    NoiseTable noise;            // 0x0C

    WaterSignal() { type = kWaterSignal_None; }
    WaterSignal(int type, float freq, float amp) { DistortionWave__Init(this, type, freq, amp); }
    int IsOn() const { return type != 0; }
};
SIZE_CHECK(WaterSignal, 0x14);
OFFSET_CHECK(WaterSignal, noise, 0x0C);

// The same in the settings of a surface.
struct WaterSignalDef {
    F32 Freq;
    F32 Amp;
    char Type[0x20];
};
SIZE_CHECK(WaterSignalDef, 0x28);

// Texture layer in the settings of a surface. The fields have the names of the settings, LayerN_<name>.
struct WaterLayerDef {
    S32 textureIndex;
    char method[0x20];           // 0x04, DECAL, REPLACE, MODULATE, INTERPOLATE, CONSTANTALPHA or DOTPRODUCT
    char blend[0x20];            // 0x24, DIFFUSE, SATURATE, FIXEDALPHA, ...
    S32 noFilter;                // 0x44
    S32 diffuseMap;              // 0x48
    F32 uWrap, vWrap;            // 0x4C
    char mapType[0x20];          // 0x54, the names of WaterMapType
    Vec3f light;                 // 0x74
    F32 lowHeight, highHeight;   // 0x80
    F32 turbXFactor, turbYFactor;// 0x88
    WaterSignalDef uSignal;      // 0x90
    WaterSignalDef vSignal;      // 0xB8
    F32 uFlow, vFlow;            // 0xE0
    WaterLayerDef() {}
};
SIZE_CHECK(WaterLayerDef, 0xE8);
OFFSET_CHECK(WaterLayerDef, uWrap, 0x4C);
OFFSET_CHECK(WaterLayerDef, light, 0x74);
OFFSET_CHECK(WaterLayerDef, uSignal, 0x90);
OFFSET_CHECK(WaterLayerDef, uFlow, 0xE0);

// Settings of a water surface, file water%d.var. The fields up to layers have the names of the settings.
struct WaterSurfaceDef {
    Vec3f position;
    Vec3f euler;                 // 0x0C, degrees
    char sidePathA[0x20];        // 0x18, with both paths the surface is spread between them
    char sidePathB[0x20];        // 0x38
    S32 xPoints, yPoints;        // 0x58
    F32 xGridSize, yGridSize;    // 0x60, size of the whole grid
    S32 baseColor[4];            // 0x68
    S32 lighting;                // 0x78
    S32 lockEdges;               // 0x7C
    S32 isSeeThru;               // 0x80
    S32 isVisible;               // 0x84
    S32 wantVertexColors;        // 0x88
    S32 castShadows;             // 0x8C
    S32 defaultVertexColor[4];   // 0x90
    Vec3f shadowLightSource;     // 0xA0
    S32 shadowColor[4];          // 0xAC
    F32 shadowLightYFactor;      // 0xBC
    F32 shadowTestD;             // 0xC0
    S32 usePhysics;              // 0xC4
    F32 waveSpeed;               // 0xC8
    F32 viscosity;               // 0xCC
    S32 autoFindSurfaces;        // 0xD0
    F32 geometryAnimateLOD;      // 0xD4
    F32 textureAnimateLOD;       // 0xD8
    F32 nothingLOD;              // 0xDC
    WaterSignalDef wave;         // 0xE0
    WaterSignalDef xSignal;      // 0x108
    WaterSignalDef ySignal;      // 0x130
    char textureFile[0x80];      // 0x158
    WaterLayerDef layers[6];     // 0x1D8
    S32 layerCount;              // 0x748
};
SIZE_CHECK(WaterSurfaceDef, 0x74C);
OFFSET_CHECK(WaterSurfaceDef, xPoints, 0x58);
OFFSET_CHECK(WaterSurfaceDef, baseColor, 0x68);
OFFSET_CHECK(WaterSurfaceDef, castShadows, 0x8C);
OFFSET_CHECK(WaterSurfaceDef, shadowColor, 0xAC);
OFFSET_CHECK(WaterSurfaceDef, usePhysics, 0xC4);
OFFSET_CHECK(WaterSurfaceDef, geometryAnimateLOD, 0xD4);
OFFSET_CHECK(WaterSurfaceDef, wave, 0xE0);
OFFSET_CHECK(WaterSurfaceDef, textureFile, 0x158);
OFFSET_CHECK(WaterSurfaceDef, layers, 0x1D8);

// How a layer gets its texture coordinates (the names are the values of the setting "mapType").
enum WaterMapType {
    kWaterMap_Diffuse = 0,
    kWaterMap_Specular = 1,
    kWaterMap_Environment = 2,
    kWaterMap_Height = 3,
    kWaterMap_NegHeight = 4,
    kWaterMap_AbsHeight = 5,
    kWaterMap_Turbulence = 6,
    kWaterMap_BumpMap = 7
};

// Texture layer after its settings were parsed, for WaterMesh__SetupMaterial (name descriptive).
struct WaterLayerParams {
    S32 textureIndex;
    S32 tevMode;                 // MaterialStage::tevMode
    S32 blendMode;               // MaterialStage::blendMode
    S32 filter;
    S32 diffuseMap;              // 0x10
    F32 uWrap, vWrap;
    S32 mapType;                 // 0x1C, WaterMapType
    Vec3f light;                 // 0x20
    F32 low, high;               // 0x2C, height range or turbulence factors
    WaterLayerParams() {}
};
SIZE_CHECK(WaterLayerParams, 0x34);
OFFSET_CHECK(WaterLayerParams, mapType, 0x1C);
OFFSET_CHECK(WaterLayerParams, low, 0x2C);

// Texture layer of a WaterMesh (name descriptive).
struct WaterMeshLayer {
    S32 mapType;                 // WaterMapType
    S32 coordMode;               // 0x04, how the coordinates are made, from WaterMesh__ClampTextureCount
    F32 uWrap, vWrap;            // 0x08, times the texture is repeated
    WaterSignal uSignal;         // 0x10
    WaterSignal vSignal;         // 0x24
    F32 uFlow, vFlow;            // 0x38, per second
    F32 uTime, vTime;            // 0x40, for the flow
    Vec3f light;                 // 0x48, to the light in the world; or low, high and 0.5 / (high - low)
    Vec3f localLight;            // 0x54, the light in the space of the mesh
};
SIZE_CHECK(WaterMeshLayer, 0x60);
OFFSET_CHECK(WaterMeshLayer, uSignal, 0x10);
OFFSET_CHECK(WaterMeshLayer, uFlow, 0x38);
OFFSET_CHECK(WaterMeshLayer, localLight, 0x54);

// WaterCell::flags
enum WaterCellFlag {
    kWaterCell_Fixed = 1,        // does not move
    kWaterCell_Shadow = 2
};

// Point of the grid of a WaterMesh (name as in the recovered function names).
struct WaterCell {
    Vec3f* positions[2];         // places in the vertex buffer that follow the cell
    Vec3f* normals[2];           // 0x08
    Color* colors[2];            // 0x10
    Vec2f* texCoords[2][6];      // 0x18
    U32 flags;                   // 0x48, WaterCellFlag
    Vec3f pos;                   // 0x4C, at rest
    Vec2f uv[6];                 // 0x58, at rest
    F32 phase[3];                // 0x88, of the three signals
    struct Phase {
        F32 u, v;
        void SetU(float value) { u = value; }
        void SetV(float value) { v = value; }
    } uvPhase[6];                // 0x94, of the signals of each layer
    Vec3f view;                  // 0xC4, direction to the camera
    F32 height;                  // 0xD0
    F32 step;                    // 0xD4
    F32 vel;                     // 0xD8
    F32 stiffness;               // 0xDC

    WaterCell()
    {
        for (int i = 0; i < 2; i++) {
            positions[i] = 0;
            normals[i] = 0;
            colors[i] = 0;
            for (int j = 0; j < 6; j++) texCoords[i][j] = 0;
        }
        flags = 0;
    }
    void AddNormal(Vec3f* p)
    {
        for (int k = 0; k < 2; k++) {
            if (!normals[k]) {
                normals[k] = p;
                return;
            }
        }
    }
};
SIZE_CHECK(WaterCell, 0xE0);
OFFSET_CHECK(WaterCell, texCoords, 0x18);
OFFSET_CHECK(WaterCell, pos, 0x4C);
OFFSET_CHECK(WaterCell, phase, 0x88);
OFFSET_CHECK(WaterCell, view, 0xC4);
OFFSET_CHECK(WaterCell, height, 0xD0);

// WaterMesh::flags
enum WaterMeshFlag {
    kWaterMesh_NoUpdate = 1,
    kWaterMesh_NoDraw = 2
};

// Animated grid that shows a water surface (name as in the recovered function names).
struct WaterMesh : RenderBounds {
    S32 pool;                    // 0x40, index of the WaterPool whose ripples it shows, or -1
    S32 layerCount;              // 0x44
    TextureSet* textures;        // 0x48
    Mtx44 inverse;               // 0x4C, world to mesh
    Instance* instance;          // 0x8C
    WaterCell* cells;            // 0x90, xPoints * yPoints
    S32 xPoints, yPoints;        // 0x94
    F32 dx, dy, invDx, invDy;    // 0x9C, distance between two cells
    WaterVertices vertices;      // 0xAC
    ProcModel model;             // 0xB0
    InstanceInfo* instanceInfo;  // 0xCC
    S32 lighting;                // 0xD0
    F32 geometryAnimateLOD;      // 0xD4, distances from the camera
    F32 textureAnimateLOD;
    F32 nothingLOD;
    WaterSignal xSignal, ySignal;// 0xE0
    WaterSignal wave;            // 0x108, height
    Material* material;          // 0x11C
    S32 stageCount;              // 0x120
    WaterMeshLayer layers[6];    // 0x124
    S32 needNormals;             // 0x364
    S32 needView;                // 0x368
    S32 bumpMap;                 // 0x36C
    Vec3f* normals;              // 0x370
    S32 physics;                 // 0x374
    F32 damping;                 // 0x378, 1 - viscosity
    S32 hasClip;                 // 0x37C
    ClipRect clip;               // 0x380, the edges of the grid; its z is the y of the mesh
    Aabb* worldBox;              // 0x390, of the instance
    U32 flags;                   // 0x394, WaterMeshFlag
    F32 level, targetLevel;      // 0x398
    F32 levelSpeed;              // 0x3A0
    F32 time, dt;                // 0x3A4
    S32 updated;                 // 0x3AC, updated at least once
    WaterMesh* prev;             // 0x3B0
    WaterMesh* next;

    WaterMesh();
    virtual ~WaterMesh();
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance);
    virtual int CastSegment(const Segment* seg, void* hit, Vec3f* flow);    // slot 7, 0x802E359C, hit: a WaterHit

    WaterCell* Cell(int x, int y) { return &cells[x + y * xPoints]; }
};
SIZE_CHECK(WaterMesh, 0x3B8);
OFFSET_CHECK(WaterMesh, pool, 0x40);
OFFSET_CHECK(WaterMesh, instance, 0x8C);
OFFSET_CHECK(WaterMesh, vertices, 0xAC);
OFFSET_CHECK(WaterMesh, lighting, 0xD0);
OFFSET_CHECK(WaterMesh, xSignal, 0xE0);
OFFSET_CHECK(WaterMesh, material, 0x11C);
OFFSET_CHECK(WaterMesh, layers, 0x124);
OFFSET_CHECK(WaterMesh, needNormals, 0x364);
OFFSET_CHECK(WaterMesh, damping, 0x378);
OFFSET_CHECK(WaterMesh, worldBox, 0x390);
OFFSET_CHECK(WaterMesh, level, 0x398);
OFFSET_CHECK(WaterMesh, updated, 0x3AC);

// Water surface between two paths, a river (name as in the recovered function names).
struct WaterPathMesh : WaterMesh {
    Path* sidePathA;             // 0x3B8
    Path* sidePathB;

    WaterPathMesh();
    virtual ~WaterPathMesh();
    virtual int CastSegment(const Segment* seg, void* hit, Vec3f* flow);    // 0x802E6B4C
};
SIZE_CHECK(WaterPathMesh, 0x3C0);

// WaterCellChange::mask, the members that are set
enum WaterCellChangeFlag {
    kCellChange_Fixed = 1,
    kCellChange_Pos = 2,
    kCellChange_Stiffness = 4,
    kCellChange_Color = 8,
    kCellChange_Shadow = 0x10
};

// Change of one cell, for WaterMesh__TryGetCell.
struct WaterCellChange {
    U32 mask;                    // WaterCellChangeFlag
    S32 fixed;
    Vec3f pos;                   // 0x08
    F32 stiffness;               // 0x14
    Color color;                 // 0x18
    S32 shadow;                  // 0x1C
};
SIZE_CHECK(WaterCellChange, 0x20);

// Actor that makes waves (name from Water__AddInteractingActor).
struct WaterActor {
    CActor* actor;
    F32 maxSpeed, power;
    WaterActor* prev;            // 0x0C
    WaterActor* next;
};
SIZE_CHECK(WaterActor, 0x14);

// Point that makes waves (name descriptive).
struct WaterPoint {
    Vec3f* pos;
    Vec3f* vel;                  // 0: full power
    F32 maxSpeed, power;
    WaterPoint* prev;            // 0x10
    WaterPoint* next;
};
SIZE_CHECK(WaterPoint, 0x18);

// All water surfaces (name descriptive).
class CWaterMgr {
public:
    S32 layerCount;              // of the surface that is being made
    List<WaterMesh> surfaces;    // 0x04
    List<WaterActor> actors;     // 0x14
    List<WaterPoint> points;     // 0x24
    S32 unk_34;

    CWaterMgr() asm("Water__ctor");
};
SIZE_CHECK(CWaterMgr, 0x38);
OFFSET_CHECK(CWaterMgr, actors, 0x14);
OFFSET_CHECK(CWaterMgr, points, 0x24);

// Water pools: a height function made of waves, rings, wakes and noise, drawn as a quadtree.

// Texture layer in the settings of a pool. The fields have the names of the settings, LayerN_<name>.
struct WaterPoolLayerDef {
    S32 textureIndex;
    U8 pointsample;              // 0x04
    char method[0x20];           // 0x05
    char blend[0x20];
    char mapType[0x20];          // 0x45
    F32 uWrap, vWrap;            // 0x68
    F32 uFlowRate, vFlowRate;
    S32 fadeEdges, fadeCenter, fadeHeight;       // 0x78
    F32 opacityOverTime, opacity;// 0x84
    Vec3f vertexAdj, normalAdj, light;           // 0x8C
};
SIZE_CHECK(WaterPoolLayerDef, 0xB0);
OFFSET_CHECK(WaterPoolLayerDef, uWrap, 0x68);
OFFSET_CHECK(WaterPoolLayerDef, vertexAdj, 0x8C);

struct WaterPoolCellDef {
    U8 inUse, receiveShadows, runPhysics, collides, clampN, clampS, clampE, clampW, scaleWaveOnDepth, slowWavesOnDepth;
};

// Settings of a water pool, file waterp%d.var. The fields have the names of the settings.
struct WaterPoolDef {
    S32 disableVisRegion;
    F32 cellSizeX, cellSizeZ;
    U8 subDivNodes, maxSubDivDepth, minSubDivDepth;      // 0x0C
    U8 dampenSubDivisions, shadowSubDivisions, physicsSubDivisions;
    F32 physicsWaveSpeed, physicsElasticity, physicsForce, physicsTrailAffector;     // 0x14
    S32 useAniHF, usePhysics, isVisible;                 // 0x24
    F32 spriteFlowX, spriteFlowZ;                        // 0x30
    char textureFile[0x64];                              // 0x38
    WaterPoolLayerDef layers[5];                         // 0x9C
    U8 cellsX, cellsZ;                                   // 0x40C
    Vec3f position;                                      // 0x410
    F32 angle;
    WaterPoolCellDef cells[10][10];                      // 0x420
    S32 wakePointCount;                                  // 0x808
    F32 wakeRadius, wakeHeight, wakeLifetime;
    F32 wakeForwardContribution, wakePerpendicularContribution;      // 0x818
    F32 unk_820;
    F32 wakeTrailAffector, wakeDelay;                    // 0x824
    F32 ringAttack, ringSustain, ringRelease;            // 0x82C
    F32 ringGrowRate, ringWaveLength;
    F32 ringWaveStartPosition, ringWaveHeight, ringWavePhaseShift;
    F32 unk_84C;
    Vec3f noiseScale;                                    // 0x850
    F32 noiseFrequency;                                  // 0x85C
};
SIZE_CHECK(WaterPoolDef, 0x860);
OFFSET_CHECK(WaterPoolDef, physicsWaveSpeed, 0x14);
OFFSET_CHECK(WaterPoolDef, textureFile, 0x38);
OFFSET_CHECK(WaterPoolDef, layers, 0x9C);
OFFSET_CHECK(WaterPoolDef, position, 0x410);
OFFSET_CHECK(WaterPoolDef, cells, 0x420);
OFFSET_CHECK(WaterPoolDef, wakePointCount, 0x808);
OFFSET_CHECK(WaterPoolDef, wakeTrailAffector, 0x824);
OFFSET_CHECK(WaterPoolDef, ringAttack, 0x82C);
OFFSET_CHECK(WaterPoolDef, noiseScale, 0x850);

// Texture that floats on a pool, a splash ring for example (name descriptive).
struct WaterRipple {
    Mtx44 mtx;                   // texture matrix
    U32 color;                   // 0x40, white with the alpha
    U16 texture;                 // 0x44, index, then texture id
    char unk_46[2];
    F32 timeLeft;                // 0x48, 0: does not end
    WaterPool* pool;             // 0x4C
    Vec3f pos;                   // 0x50
    Vec3f offset;                // 0x5C
    F32 angle, spin;             // 0x68
    F32 growEnd, shrinkStart;    // 0x70, values of timeLeft
    F32 size;                    // 0x78
    F32 growRate, shrinkRate;
    F32 fadeInEnd, fadeOutStart; // 0x84, values of timeLeft
    F32 alpha;                   // 0x8C
    F32 fadeInRate, fadeOutRate;
    S32 blendMode;               // 0x98
};
SIZE_CHECK(WaterRipple, 0x9C);
OFFSET_CHECK(WaterRipple, pool, 0x4C);
OFFSET_CHECK(WaterRipple, angle, 0x68);
OFFSET_CHECK(WaterRipple, size, 0x78);
OFFSET_CHECK(WaterRipple, alpha, 0x8C);

// Adds to the height of a pool for some time (name as in the recovered function names).
struct WaterWaveGenerator {
    char unk_00[0x1C];
    F32 timeLeft;                // 0x1C, 0: does not end
    F32 duration;                // 0x20
    S32 unk_24;
    // the vtable pointer is here, at 0x28
    virtual ~WaterWaveGenerator();                           // slot 0
    virtual int Step(float dt, float dx, float dz);          // slot 1, not 0 when it has ended
    virtual float GetHeight(float time, float x, float z) = 0;   // slot 2
    virtual void WaterWaveGenerator_v03();                   // slot 3
};
SIZE_CHECK(WaterWaveGenerator, 0x2C);
OFFSET_CHECK(WaterWaveGenerator, timeLeft, 0x1C);

// Ring that grows around a point (name descriptive; no code of the game makes one).
struct WaterRingWave : WaterWaveGenerator {
    F32 x, z;                    // 0x2C
    F32 attack, sustain, release;// 0x34
    F32 growRate;                // 0x40
    S32 unk_44;
    F32 startPosition;           // 0x48
    F32 waveNumber;              // 0x4C
    F32 amp;                     // 0x50
    F32 length, invLength;       // 0x54

    virtual ~WaterRingWave();
    virtual int Step(float dt, float dx, float dz);
    virtual float GetHeight(float time, float x, float z);
    virtual void WaterWaveGenerator_v03();
};
SIZE_CHECK(WaterRingWave, 0x5C);
OFFSET_CHECK(WaterRingWave, attack, 0x34);
OFFSET_CHECK(WaterRingWave, amp, 0x50);

// Point of a wake behind something that moves through a pool.
struct WaterWakePoint {
    Vec2f pos, vel;
    F32 life;                    // 1 at the start, below 0: unused
    F32 amp;
};
SIZE_CHECK(WaterWakePoint, 0x18);

// Something that floats in a pool and disturbs it (name descriptive).
struct WaterPoolFloater {
    F32 minRadius, maxRadius;    // rings of finer cells around it
    U8 rings;                    // 0x08
    S32 unk_0C;                  // set to 0 when the avatar is made
    F32 weight;                  // 0x10
    F32 topSpeed;                // 0x14
    // the vtable pointer is here, at 0x18
    virtual const Vec3f& GetPos();       // slot 0
    virtual void* GetShape();            // slot 1, oriented box
    virtual const Vec3f& GetVel();       // slot 2
};
SIZE_CHECK(WaterPoolFloater, 0x1C);
OFFSET_CHECK(WaterPoolFloater, weight, 0x10);

// Oriented box with the rotation and the position that it points to. The first 0x28 bytes are a collision shape.
struct WaterPoolVolume {
    S32 type;                    // 2
    Aabb box;                    // 0x04
    F32 radius;                  // 0x1C
    Mtx33* rotRef;               // 0x20
    Vec3f* posRef;
    Mtx33 rot;                   // 0x28
    Vec3f pos;                   // 0x4C

    WaterPoolVolume()
    {
        type = 2;
        rotRef = &rot;
        posRef = &pos;
    }
};
SIZE_CHECK(WaterPoolVolume, 0x58);
OFFSET_CHECK(WaterPoolVolume, rot, 0x28);

// Ring that started at a point of a pool.
struct WaterRingHit {
    F32 x, z;
    F32 time;
    WaterRingHit() {}
};
SIZE_CHECK(WaterRingHit, 0x0C);

struct WaterPoolSurface;

// Simulated water pool (name as in the recovered function names).
struct WaterPool {
    RingRef<WaterPoolSurface> surfaces;
    S32 id;                      // 0x08
    S32 unk_0C;
    RingRef<WaterRipple> ripples;// 0x10
    WaterPoolVolume volume;      // 0x18
    WaterPoolVolume levelVolume; // 0x70, `volume` moved up by `level`
    char unk_C8[0x18];
    RingRef<WaterWaveGenerator> waves;   // 0xE0
    F32 waveDriftX, waveDriftZ;  // 0xE8
    WaterRingHit rings[3];       // 0xF0
    F32 ringAttack, ringSustain, ringRelease;    // 0x114
    F32 ringGrowRate, ringWaveLength;            // 0x120
    F32 ringWaveStartPosition, ringWaveHeight;   // 0x128
    F32 ringEnd;                 // 0x130, WaterPoolDef::unk_84C
    F32 ringWavePhaseShift;      // 0x134
    F32 level, targetLevel;      // 0x138
    F32 levelSpeed;              // 0x140
    RingRef<WaterPoolFloater> floaters;  // 0x144
    F32 spriteFlowX, spriteFlowZ;// 0x14C
    F32 time, dt;                // 0x154
    F32 cellSizeX, cellSizeZ;    // 0x15C
    F32 invCellSizeX, invCellSizeZ;
    Vec3f position;              // 0x16C
    F32 angle;                   // 0x178
    Mtx44 invFrame, frame;       // 0x17C
    Mtx44 invWorld, world;       // 0x1FC, the unit square scaled to one cell
    Vec3f noiseScale;            // 0x27C
    F32 noiseFrequency;          // 0x288
    F32 physicsForce;            // 0x28C
    F32 physicsTrailAffector;    // 0x290
    WaterWakePoint* wakePoints;  // 0x294
    S32 wakeNext;                // 0x298
    S32 wakePointCount;          // 0x29C
    F32 wakeRadiusSq;            // 0x2A0
    S32 unk_2A4;
    F32 wakeHeight;              // 0x2A8
    char unk_2AC[8];
    F32 wakeForwardContribution; // 0x2B4
    F32 wakePerpendicularContribution;
    F32 wakeMinSpeed;            // 0x2BC, share of topSpeed
    F32 wakeLag;                 // 0x2C0, seconds that a wake starts behind
    F32 wakeFade;                // 0x2C4
    S32 wakeActive;              // 0x2C8
    char* name;                  // 0x2CC

    const Mtx44& InvWorld() const { return invWorld; }
};
SIZE_CHECK(WaterPool, 0x2D0);
OFFSET_CHECK(WaterPool, volume, 0x18);
OFFSET_CHECK(WaterPool, waves, 0xE0);
OFFSET_CHECK(WaterPool, rings, 0xF0);
OFFSET_CHECK(WaterPool, ringAttack, 0x114);
OFFSET_CHECK(WaterPool, level, 0x138);
OFFSET_CHECK(WaterPool, floaters, 0x144);
OFFSET_CHECK(WaterPool, time, 0x154);
OFFSET_CHECK(WaterPool, position, 0x16C);
OFFSET_CHECK(WaterPool, invFrame, 0x17C);
OFFSET_CHECK(WaterPool, noiseScale, 0x27C);
OFFSET_CHECK(WaterPool, wakePoints, 0x294);
OFFSET_CHECK(WaterPool, wakeForwardContribution, 0x2B4);
OFFSET_CHECK(WaterPool, wakeFade, 0x2C4);
OFFSET_CHECK(WaterPool, name, 0x2CC);

// WaterPoolLayer::flags
enum WaterPoolLayerFlag {
    kWaterPoolLayer_FadeMap = 2,         // alpha from the fade map
    kWaterPoolLayer_FadeMapInverse = 4,  // with both flags the alpha follows the height
    kWaterPoolLayer_FadeHeight = 6
};

// How a layer of a pool gets its texture coordinates (WaterPoolLayer::mapType).
enum WaterPoolMapType {
    kPoolMap_Planar = 0,
    kPoolMap_Reflection = 1,
    kPoolMap_Specular = 2,
    kPoolMap_Screen = 3,         // copy of the screen
    kPoolMap_PlanarTurned = 4    // u and v exchanged
};

// Texture layer of a WaterPoolSurface (name descriptive).
struct WaterPoolLayer {
    U32 flags;                   // WaterPoolLayerFlag
    S32 unk_04;
    S32 tevMode;                 // 0x08
    S32 filter;                  // 0x0C
    S32 blendMode;               // 0x10
    U32 mapType;                 // 0x14, WaterPoolMapType
    F32 uWrap, vWrap;            // 0x18
    F32 uFlowRate, vFlowRate;    // 0x20
    Vec3f vertexAdj;             // 0x28
    Vec3f normalAdj;             // 0x34
    Vec3f light;                 // 0x40
    char unk_4C[0x0C];
    F32 opacityPeriod;           // 0x58, seconds, negative while the opacity falls
    F32 opacity;                 // 0x5C, bounces between 0 and 1

    void Step(float dt)
    {
        if (opacityPeriod == 0.0f) return;
        opacity += 1.0f / opacityPeriod * dt;
        if (opacity < 0.0f) {
            opacity = -opacity;
            opacityPeriod = -opacityPeriod;
        } else if (opacity > 1.0f) {
            opacity = 2.0f - opacity;
            opacityPeriod = -opacityPeriod;
        }
    }
};
SIZE_CHECK(WaterPoolLayer, 0x60);
OFFSET_CHECK(WaterPoolLayer, mapType, 0x14);
OFFSET_CHECK(WaterPoolLayer, vertexAdj, 0x28);
OFFSET_CHECK(WaterPoolLayer, light, 0x40);
OFFSET_CHECK(WaterPoolLayer, opacity, 0x5C);

// Quadtree node of a WaterPoolSurface; 0xFF stands for no node.
struct WaterPoolNode {
    U8 parent;
    U8 quad;                     // which quarter of the parent
    U8 depth;
    U8 kids[4];                  // 0x03
    U8 west, east, north, south; // 0x07, the parents of the neighbours of the same size
    U8 around[4][4];             // 0x0B, for each quarter the nodes that split the quarter to its west, east, north and south
    U8 aroundCount[4];           // 0x1B
};
SIZE_CHECK(WaterPoolNode, 0x1F);

// Points of the four quarters of a node: middles of the edges and centres, with their normals.
struct WaterPoolPatch {
    Vec3f mid[4], center[4];
    Vec3f midNormal[4], centerNormal[4];         // 0x60
};
SIZE_CHECK(WaterPoolPatch, 0xC0);

// Lasting swell along a segment or an arc (name descriptive).
struct WaterPoolSwell {
    F32 radius, amp;
    Vec3f a;                     // start of the segment, or centre of the arc
    S32 kind;                    // 0x14, 0: segment, 1: arc
    F32 b[3];                    // 0x18, end of the segment, or radius, first and last angle of the arc
};
SIZE_CHECK(WaterPoolSwell, 0x24);

struct WaterPoolSwells {
    WaterPoolSwell* items;
    S32 count;

    int Count() const { return count; }
    WaterPoolSwell& operator[](int i) { return items[i]; }
};

// Byte map over the unit square, sampled by Bilinear__SampleByteGrid.
struct WaterPoolByteMap {
    S32 width;                   // values per row
    S32 cells;                   // cells per unit
    S32 unk_08[3];
    U8* data;                    // 0x14
    ~WaterPoolByteMap();         // 0x80306C44
};
SIZE_CHECK(WaterPoolByteMap, 0x18);

// Float map over the unit square, sampled by Bilinear__SampleFloatGrid.
struct WaterPoolFloatMap {
    S32 width;                   // values per row
    S32 cells;                   // cells per unit
    S32 unk_08[3];
    F32* data;                   // 0x14
    ~WaterPoolFloatMap();        // 0x80306BF8
};
SIZE_CHECK(WaterPoolFloatMap, 0x18);

// One cell of a WaterPool, drawn as a quadtree over the unit square (name descriptive).
struct WaterPoolSurface : RenderBounds {
    WaterPool* pool;             // 0x40
    Instance* instance;          // 0x44
    InstanceInfo* instanceInfo;  // 0x48
    Mtx44 toLocal;               // 0x4C
    char unk_8C[0x90];
    F32 cellX, cellZ;            // 0x11C, place in the pool
    F32 sizeX, invSizeX;         // 0x124
    F32 sizeZ, invSizeZ;         // 0x12C
    U8 minDepth;                 // 0x134
    U8 maxDepth;                 // 0x135
    char unk_136[2];
    S32 nodeCapacity;            // 0x138
    S32 nodeCount;               // 0x13C
    WaterPoolNode* nextNode;     // 0x140
    WaterPoolNode* nodes;        // 0x144
    F32 time;                    // 0x148
    ClipRect clip;               // 0x14C, part of the cell that can be hit
    WaterPoolPatch* patches;     // 0x15C, one for each node
    Vec3f corners[5];            // 0x160, of the root, the last is the centre
    Vec3f cornerNormals[5];      // 0x19C
    WaterPoolLayer* layers;      // 0x1D8
    S32 layerCount;              // 0x1DC
    Vec3f eye;                   // 0x1E0, camera in the space of the pool, scaled to cells
    S32 unk_1EC;
    WaterVertices layerVertices[5];    // 0x1F0
    ProcModel layerModels[5];    // 0x204
    S32 unk_290;
    ProcModel rippleModels[10];  // 0x294
    WaterVertices rippleVertices[10];  // 0x3AC
    WaterPoolFloatMap grid;      // 0x3D4, of the physics; the four arrays that follow lie in its data
    F32* gridHeights;            // 0x3EC
    F32* gridVels;               // 0x3F0
    F32* gridSteps;              // 0x3F4
    F32* gridScales;             // 0x3F8
    F32 gridDamping;             // 0x3FC
    S32 usePhysics;              // 0x400
    WaterPoolByteMap fadeMap;    // 0x404
    ProcModel lightModel;        // 0x41C
    WaterVertices lightVertices; // 0x438
    S16 lightTexture;            // 0x43C, 0: no light layer
    char unk_43E[2];
    WaterPoolFloatMap unk_440;
    WaterPoolSwells swells;      // 0x458

    virtual ~WaterPoolSurface();
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance);
};
OFFSET_CHECK(WaterPoolSurface, toLocal, 0x4C);
OFFSET_CHECK(WaterPoolSurface, cellX, 0x11C);
OFFSET_CHECK(WaterPoolSurface, minDepth, 0x134);
OFFSET_CHECK(WaterPoolSurface, nodes, 0x144);
OFFSET_CHECK(WaterPoolSurface, patches, 0x15C);
OFFSET_CHECK(WaterPoolSurface, cornerNormals, 0x19C);
OFFSET_CHECK(WaterPoolSurface, layers, 0x1D8);
OFFSET_CHECK(WaterPoolSurface, layerVertices, 0x1F0);
OFFSET_CHECK(WaterPoolSurface, layerModels, 0x204);
OFFSET_CHECK(WaterPoolSurface, rippleModels, 0x294);
OFFSET_CHECK(WaterPoolSurface, rippleVertices, 0x3AC);
OFFSET_CHECK(WaterPoolSurface, grid, 0x3D4);
OFFSET_CHECK(WaterPoolSurface, gridHeights, 0x3EC);
OFFSET_CHECK(WaterPoolSurface, usePhysics, 0x400);
OFFSET_CHECK(WaterPoolSurface, lightModel, 0x41C);
OFFSET_CHECK(WaterPoolSurface, lightTexture, 0x43C);
OFFSET_CHECK(WaterPoolSurface, swells, 0x458);

// All water pools (name descriptive).
class CSplashMgr {
public:
    RingRef<WaterPool> pools;
    U32 flags;                   // 0x08, bit 0: the pools stand still
    RingRef<SpriteEffect> effects;       // 0x0C, from the files watere%d.var
};
SIZE_CHECK(CSplashMgr, 0x14);
OFFSET_CHECK(CSplashMgr, effects, 0x0C);

// Kind of leaf (name descriptive).
struct LeafType {
    char unk_00[8];
    F32 height;                  // 0x08, distance of a resting leaf from the ground
    F32 mass;                    // 0x0C, scales the random spin
    F32 weight;                  // 0x10, scales gravity
    F32 invMass;                 // 0x14
    Mtx33 inertia, invInertia;   // 0x18
};
OFFSET_CHECK(LeafType, height, 0x08);
OFFSET_CHECK(LeafType, inertia, 0x18);
OFFSET_CHECK(LeafType, invInertia, 0x3C);

// Place and motion of a leaf.
struct LeafMotion {
    Vec3f pos;
    Mtx33 rot;                   // 0x0C
    Vec3f velocity;              // 0x30
    Vec3f angularMomentum;       // 0x3C
    Vec3f force, torque;         // 0x48
    Mtx33 worldInvInertia;       // 0x60
    Vec3f spin;                  // 0x84
    S32 resting;                 // 0x90
};
SIZE_CHECK(LeafMotion, 0x94);

// Rigid body of one leaf (name as in the recovered function names).
struct Leaf {
    Mtx44* matrix;               // of the instance
    LeafType* body;              // 0x04
    Vec3f push, twist;           // 0x08, force and torque from outside
    LeafMotion motion;           // 0x20
    LeafType* type;              // 0xB4
    F32 pathPos;                 // 0xB8
    F32 unk_BC;
};
SIZE_CHECK(Leaf, 0xC0);
OFFSET_CHECK(Leaf, motion, 0x20);
OFFSET_CHECK(Leaf, type, 0xB4);

// Leaf with the instance that shows it.
struct LeafInstance {
    Instance instance;
    InstanceInfo info;           // 0xB0
    Color shade[4];              // 0xF0, taken from the ground
    Leaf leaf;                   // 0x100
};
SIZE_CHECK(LeafInstance, 0x1C0);
OFFSET_CHECK(LeafInstance, shade, 0xF0);
OFFSET_CHECK(LeafInstance, leaf, 0x100);

// Something that blows leaves about (name descriptive).
struct LeafMover {
    CActor* actor;
    S32 side;                    // 0x04, view that sees the leaves, -1: the nearer one
    F32 radius;                  // 0x08
    F32 strength;                // 0x0C
    F32 nearRadius;              // 0x10
    F32 distSq;                  // 0x14, to the cluster handled last
    F32 speedSq;                 // 0x18
    F32 speedScale;              // 0x1C
    Vec3f along, across;         // 0x20, axes of the actor
    F32 power;                   // 0x38, 0..1 from the speed
    Path* path;                  // 0x3C
    F32 pathPos;                 // 0x40
};
SIZE_CHECK(LeafMover, 0x44);
OFFSET_CHECK(LeafMover, along, 0x20);
OFFSET_CHECK(LeafMover, power, 0x38);

// Leaves that fly around a mover (name as in the recovered function names).
struct LeafGroup : LeafMover {
    F32 halfWidth;               // 0x44, of the strip ahead of the actor that has the leaves
    F32 length;                  // 0x48, of that strip
    F32 viewDistSq;              // 0x4C
    F32 nearSq;                  // 0x50
    Path* stripPath;             // 0x54, that the strip follows, may be 0
    LeafInstance* leaves;        // 0x58
    S32 count;                   // 0x5C
    S32 spawning;                // 0x60
    S32 visible;                 // 0x64
    LeafGroup* prev;             // 0x68
    LeafGroup* next;
};
SIZE_CHECK(LeafGroup, 0x70);
OFFSET_CHECK(LeafGroup, leaves, 0x58);
OFFSET_CHECK(LeafGroup, prev, 0x68);

// Leaves that lie on the ground in a circle (name as in the recovered function names).
struct LeafCluster {
    Vec3f pos;
    F32 viewDistSq;              // 0x0C
    F32 radius;                  // 0x10
    S32 temporary;               // 0x14, deleted when out of sight
    S32 active;                  // 0x18
    S32 visible;                 // 0x1C
    LeafInstance* leaves;        // 0x20
    S32 count;                   // 0x24
    LeafCluster* prev;           // 0x28
    LeafCluster* next;
};
SIZE_CHECK(LeafCluster, 0x30);
OFFSET_CHECK(LeafCluster, leaves, 0x20);
OFFSET_CHECK(LeafCluster, prev, 0x28);

struct LeafSystemEntry {
    char unk_00[0x7C];
    LeafSystemEntry* prev;       // 0x7C
    LeafSystemEntry* next;
};
SIZE_CHECK(LeafSystemEntry, 0x84);

// Leaves on the ground and in the wind (name as in the recovered function names).
class LeafSystem {
public:
    List<LeafSystemEntry> unk_00;
    S32 unk_10;
    LeafMover movers[8];         // 0x14
    S32 moverCount;              // 0x234
    List<LeafGroup> groups;      // 0x238
    F32 fadeScale;               // 0x248
    F32 fadeStartSq;             // 0x24C
    F32 fadeRate;                // 0x250, per second
    List<LeafCluster> clusters;  // 0x254
};
SIZE_CHECK(LeafSystem, 0x264);
OFFSET_CHECK(LeafSystem, movers, 0x14);
OFFSET_CHECK(LeafSystem, moverCount, 0x234);
OFFSET_CHECK(LeafSystem, groups, 0x238);
OFFSET_CHECK(LeafSystem, fadeScale, 0x248);
OFFSET_CHECK(LeafSystem, clusters, 0x254);

extern "C" {
extern CWaterMgr* gWater;
extern CSplashMgr* gSplashes;
extern LeafSystem* gWorldFx612;          // the leaf system
}

#endif
