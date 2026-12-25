#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H
// Effects that are not particles: screen quads, swooshes (ribbons), tire tracks, ground decals and shadows, sprite effects
// and splashes on the water, and napalm.
#include "port/types.h"
#include "game/array.h"
#include "game/check.h"
#include "game/events.h"
#include "game/gfx.h"
#include "game/list.h"
#include "game/model.h"
#include "game/particle.h"
#include "game/pool.h"
#include "game/ring.h"
#include "game/texture.h"
#include "math/color.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "math/vec.h"

class CActor;
class Sfx3DPlayer;               // game/sound.h
struct BallisticPath;            // game/floater.h
struct TextureSet;
template <class T> struct PooledArray;
typedef PooledArray<GP(CActor)> IgnoreList; // as in game/query.h

// Corners, texture coordinates and colours of a screen quad.
struct QuadPos { F32 v[12]; };
struct QuadTexCoord { F32 v[8]; };
struct QuadColor {
    union {
        U32 c[4];
        Color rgba[4];
    };
};
SIZE_CHECK(QuadColor, 0x10);

// EffectHandle::flags
enum {
    kQuadExternalPos = 0x1,         // the arrays of the caller are used, not copied
    kQuadExternalTexCoord = 0x2,
    kQuadExternalColor = 0x4,
    kQuadWhite = 0x8,
    kQuadWholeTexture = 0x10,
    kQuadOneColor = 0x20,
    kQuadHidden = 0x40,
    kQuadSkip = 0x80,               // not to be drawn, or drawn already
    kQuadTint = 0x100,
    kQuadTextureId = 0x200,         // created with a texture id instead of an index in the current set
    kQuadTintAlpha = 0x400,
    kQuadAdditive = 0x800
};
enum { kQuadNoTexture = 0x12345678 };

// A textured quad on the screen. Name from the recovered function names.
struct EffectHandle {
    GP(EffectHandle) next;
    GP(EffectHandle) prev;
    U32 flags;                      // 0x08
    S32 unk_0C;
    U16 texture;                    // 0x10
    U16 group;                      // 0x12
    U16 priority;                   // 0x14, drawn in ascending order
    U16 unk_16;
    union {
        S32 id;                     // 0x18
        struct { U16 index; U16 serial; };
    };
    U8 alpha;                       // 0x1C
    char unk_1D[3];
    S32 sprite;                     // 0x20, index in the sprite table of the texture set
    S32 unk_24;
    QuadPos ownPos;                 // 0x28
    GP(QuadPos) pos;                // 0x58
    QuadTexCoord ownTexCoord;       // 0x5C
    GP(QuadTexCoord) texCoord;      // 0x7C
    QuadColor ownColors;            // 0x80
    GP(QuadColor) colors;           // 0x90
};
SIZE_CHECK(EffectHandle, 0x94);
OFFSET_CHECK(EffectHandle, texture, 0x10);
OFFSET_CHECK(EffectHandle, id, 0x18);
OFFSET_CHECK(EffectHandle, pos, 0x58);
OFFSET_CHECK(EffectHandle, texCoord, 0x7C);
OFFSET_CHECK(EffectHandle, colors, 0x90);

// All screen quads. Name descriptive.
struct EffectHandleMgr {
    S32 count;
    GP(EffectHandle) entries;       // 0x04
    IntrusiveList free;             // 0x08
    IntrusiveList used;             // 0x18
    GP(TextureSet) textureSet;      // 0x28, current texture set
    S32 library;                    // 0x2C, database that it is from
    U16 nextSerial;                 // 0x30
    GP(Vec3f) vertexPos;            // 0x34, double buffered like the next two
    GP(Vec2f) vertexTexCoord;       // 0x38
    GP(Color) vertexColor;          // 0x3C
    S32 buffer;                     // 0x40, half of the vertex arrays in use
    S32 vertexCount;                // 0x44
    GP(S32) profilerBars;           // 0x48, one quad for each section
    S32 profilerBarCount;           // 0x4C
    S32 unk_50[40];
    S32 unk_F0;

    EffectHandle* Get(unsigned id) { return &entries[id >> 16]; }
};
SIZE_CHECK(EffectHandleMgr, 0xF4);
OFFSET_CHECK(EffectHandleMgr, used, 0x18);
OFFSET_CHECK(EffectHandleMgr, nextSerial, 0x30);
OFFSET_CHECK(EffectHandleMgr, profilerBars, 0x48);

// SwooshDef::flags
enum {
    kSwooshDefAdditive = 0x4,
    kSwooshDefColorCurves = 0x80000000  // a curve for each of red, green and blue; otherwise the red one blends two colours
};

// Definition of a swoosh in a particle library (section 0x6A). Name after the script functions.
struct SwooshDef {
    U16 unk_00;
    U8 life;                        // 0x02, 255 is 10 seconds
    U8 range;                       // 0x03, 255 is 50
    U8 colorScale, alphaScale;      // 0x04, second edge against the first
    U16 texture;                    // 0x06
    U16 lastTexture;                // 0x08, not used
    U16 unk_0A;
    U32 flags;                      // 0x0C
    ParticleCurve curves[kCurveCount]; // 0x10
    U8 colorEnd[4];                 // 0xE8, colour where the red curve is 1
    U8 colorStart[4];               // 0xEC, colour where it is 0
};
SIZE_CHECK(SwooshDef, 0xF0);
OFFSET_CHECK(SwooshDef, curves, 0x10);

// A point of a swoosh. Name descriptive.
struct SwooshPoint {
    Vec3f pos;
    Vec3f dir;                      // 0x0C, across
    Vec3f tangent;                  // 0x18, x is 3.39e38 until it is worked out
    F32 width;                      // 0x24, half of it
    F32 time;                       // 0x28, left
    F32 alpha;                      // 0x2C
};
SIZE_CHECK(SwooshPoint, 0x30);

// SwooshStreak::flags, the low two bits say where the points come from
enum {
    kSwooshBone,
    kSwooshPoints,
    kSwooshArc,
    kSwooshManual,
    kSwooshSourceMask = 0x3,
    kSwooshActive = 0x4,
    kSwooshVisible = 0x8,
    kSwooshGrowing = 0x10,
    kSwooshReversed = 0x20,         // the two ends of the bone are exchanged
    kSwooshInset = 0x40,
    kSwooshTooFar = 0x80,
    kSwooshStraight = 0x100,        // no curve between the points
    kSwooshHasBounds = 0x200,
    kSwooshKeepEnd = 0x400,         // the last vertex is drawn too
    kSwooshVertical = 0x800
};

// A ribbon behind a moving bone or pair of points. Name from the recovered function names; the scripts say Swoosh.
struct SwooshStreak {
    union {
        U32 id;                     // 0x00
        struct { U16 index; U16 serial; };
    };
    GP(SwooshStreak) next;          // 0x04
    U16 flags;                      // 0x08
    S32 library;                    // 0x0C, of the particle system, or -1
    GP(CActor) actor;               // 0x10
    S32 bone;                       // 0x14
    F32 insetStart, insetEnd;       // 0x18, part of the bone
    GP(const Vec3f) from;           // 0x20
    GP(const Vec3f) to;             // 0x24
    GP(BallisticPath) arc;          // 0x28
    F32 arcWidth;                   // 0x2C, half of it
    F32 arcStep;                    // 0x30, time between the points
    GP(SwooshPoint) points;         // 0x34
    S32 pointCount;                 // 0x38
    S32 current;                    // 0x3C, the newest point
    F32 life;                       // 0x40
    GP(ProcModel) model;            // 0x44
    GP(VertexBufferRef) vertices;   // 0x48
    Aabb box;                       // 0x4C
    GP(SwooshDef) def;              // 0x64
    U8 color[4];                    // 0x68, without a definition, like alpha
    F32 alpha;                      // 0x6C
    F32 colorScale, alphaScale;     // 0x70
    GP(const F32) brightness;       // 0x78
    F32 minBrightness;              // 0x7C
    GP(const F32) opacity;          // 0x80
    F32 range;                      // 0x84, from the camera
    F32 distance;                   // 0x88
};
SIZE_CHECK(SwooshStreak, 0x8C);
OFFSET_CHECK(SwooshStreak, actor, 0x10);
OFFSET_CHECK(SwooshStreak, points, 0x34);
OFFSET_CHECK(SwooshStreak, box, 0x4C);
OFFSET_CHECK(SwooshStreak, def, 0x64);
OFFSET_CHECK(SwooshStreak, opacity, 0x80);

// Definition of a swoosh generator in a particle library (section 0x6C). Name descriptive.
struct SwooshGeneratorDef {
    U16 swoosh;
    U16 type;                       // 0x02, SwooshGenerator::flags, the low three bits
    F32 life;                       // 0x04, 0 for ever
    U8 lifeVar;                     // 0x08
    char unk_09[3];
    F32 range;                      // 0x0C, from the camera
    F32 orbitRadius;                // 0x10
    F32 height;                     // 0x14
    F32 riseSpeed;                  // 0x18
    F32 orbitSpeed;                 // 0x1C
    F32 interval;                   // 0x20
    F32 turn;                       // 0x24, of the first angle at each interval
    F32 width;                      // 0x28
    F32 swooshLife;                 // 0x2C, 0 for as long as it rises
    S32 perInterval;                // 0x30
    U8 orbitRadiusVar, riseSpeedVar, widthVar, swooshLifeVar; // 0x34
};
SIZE_CHECK(SwooshGeneratorDef, 0x38);
OFFSET_CHECK(SwooshGeneratorDef, orbitRadius, 0x10);
OFFSET_CHECK(SwooshGeneratorDef, perInterval, 0x30);

// SwooshGenerator::flags
enum {
    kGeneratorRising,               // spirals that rise from the center
    kGeneratorRings,                // three rings, one in each coordinate plane
    kGeneratorTypeMask = 0x7,
    kGeneratorActive = 0x8,
    kGeneratorStopped = 0x10        // its swooshes only fade out, another generator may take them
};

// Moves a set of swooshes around a point. Name from the recovered function names.
struct SwooshGenerator {
    GP(SwooshGenerator) prev;
    GP(SwooshGenerator) next;       // 0x04
    U32 flags;                      // 0x08
    S32 library;                    // 0x0C
    S32 limit;                      // 0x10, index in SwooshMgr::limitCounts, or -1
    S32 stopSerial;                 // 0x14
    GP(const Vec3f) center;         // 0x18
    Vec3f ownCenter;                // 0x1C
    F32 life;                       // 0x28, time left, 0 for ever
    F32 rangeSq;                    // 0x2C
    F32 time;                       // 0x30
    S32 current;                    // 0x34
    S32 count;                      // 0x38, of swooshes
    GP(U32) swooshes;               // 0x3C, handles
    GP(Vec3f) from;                 // 0x40, the points that each of them follows
    GP(Vec3f) to;                   // 0x44
    F32 orbitRadius;                // 0x48
    S32 orbitRadiusVar;             // 0x4C
    F32 height;                     // 0x50
    F32 riseSpeed;                  // 0x54
    S32 riseSpeedVar;               // 0x58
    F32 orbitSpeed;                 // 0x5C
    F32 width;                      // 0x60
    S32 widthVar;                   // 0x64
    F32 swooshLife;                 // 0x68
    S32 swooshLifeVar;              // 0x6C
    S32 perInterval;                // 0x70
    F32 interval;                   // 0x74
    F32 turn;                       // 0x78
    // One value for each swoosh
    GP(F32) heights;                // 0x7C
    GP(F32) angles;                 // 0x80
    GP(F32) radii;                  // 0x84
    GP(F32) riseSpeeds;             // 0x88
    GP(F32) halfWidths;             // 0x8C, across and up
    GP(F32) halfHeights;            // 0x90
    GP(F32) swooshTimes;            // 0x94, time left, 0 for one that ends at the top
    F32 firstAngle;                 // 0x98

    ~SwooshGenerator();                                                 // 0x802A179C
};
SIZE_CHECK(SwooshGenerator, 0x9C);
OFFSET_CHECK(SwooshGenerator, center, 0x18);
OFFSET_CHECK(SwooshGenerator, swooshes, 0x3C);
OFFSET_CHECK(SwooshGenerator, orbitRadius, 0x48);
OFFSET_CHECK(SwooshGenerator, heights, 0x7C);

// All swooshes and their generators. Name descriptive.
struct SwooshMgr {
    enum { kLimits = 10 };
    SList free;                     // 0x00
    SList used;                     // 0x0C
    GP(SwooshStreak) streaks;       // 0x18
    U16 nextSerial;                 // 0x1C
    S32 count;                      // 0x20
    S32 generatorCount;             // 0x24
    GP(PoolList<SwooshGenerator>) generators; // 0x28
    // Limits for the number of generators of a definition
    GP(SwooshGeneratorDef) limitDefs[kLimits]; // 0x2C
    S32 limits[kLimits];            // 0x54
    S32 limitCounts[kLimits];       // 0x7C
    S32 nextStopSerial;             // 0xA4

    SwooshStreak* Get(unsigned id) { return &streaks[id >> 16]; }
};
SIZE_CHECK(SwooshMgr, 0xA8);
OFFSET_CHECK(SwooshMgr, streaks, 0x18);
OFFSET_CHECK(SwooshMgr, generators, 0x28);
OFFSET_CHECK(SwooshMgr, nextStopSerial, 0xA4);

struct TireTrackMgr;
struct TireTrackSet;

// Up to 16 pairs of points of a track, drawn as one strip. Its render name is "TireTrack"; class name descriptive.
class TireTrackEffect : public RenderNode {
public:
    WaterVertices vertices;         // 0x48
    ProcModel model;                // 0x4C
    S32 pairCount;                  // 0x68
    S32 strip;                      // 0x6C, index of the strip in the model, or -1
    U32 color;                      // 0x70
    U32 serial;                     // 0x74, the oldest ones are used again
    U8 refs;                        // 0x78, tracks that still add to it
    U8 busy;                        // 0x79

    // Sizes for all tracks
    static F32 pieceLength;
    static F32 invSegmentLength;    // 1 / TireTrack::segmentLength
    static U16 indices[32];         // of the strip: 0, 1, 2...
    static F32 pairV[16];           // v of each pair

    TireTrackEffect();                                                  // 0x802F61C4
    virtual ~TireTrackEffect();                                         // slot 0, 0x802F6408
    virtual void Draw(Instance* inst, Mtx44* view, float distance);     // slot 1, 0x802F6560

    int IsReferenced() const
    {
        int r = 1;
        if (refs == 0) r = 0;
        return r;
    }
    int IsBusy() const
    {
        int r = 1;
        if (busy == 0) r = 0;
        return r;
    }
};
SIZE_CHECK(TireTrackEffect, 0x7C);
OFFSET_CHECK(TireTrackEffect, vertices, 0x48);
OFFSET_CHECK(TireTrackEffect, pairCount, 0x68);
OFFSET_CHECK(TireTrackEffect, refs, 0x78);

// Entry of the pool of track pieces, vtable 0x8038B150. Name descriptive.
class PooledTireTrack : public TireTrackEffect {
public:
    GP(PooledTireTrack) next;       // 0x7C
    GP(PooledTireTrack) prev;       // 0x80
    char unk_84[0x84];

    PooledTireTrack() {}
    virtual ~PooledTireTrack();                                         // slot 0, 0x802F6618
};
SIZE_CHECK(PooledTireTrack, 0x108);
OFFSET_CHECK(PooledTireTrack, next, 0x7C);

// How the pieces of one kind of track are drawn, with the pieces that exist. Name descriptive.
struct TireTrackSet {
    GP(TireTrackMgr) mgr;
    GP(char) name;                  // 0x04, file of the texture
    S32 library;                    // 0x08
    Material material;              // 0x0C, with one stage
    GP(TextureSet) textureSet;      // 0x3C
    List<PooledTireTrack> pieces;   // 0x40

    TireTrackSet(TireTrackMgr* mgr, const char* name, float alpha);     // 0x802F6638
    ~TireTrackSet();                                                    // 0x802F66F0

    // The first piece that no track uses.
    PooledTireTrack* Oldest() const
    {
        PooledTireTrack* p = pieces.head;
        while (p) {
            if (!p->IsReferenced() && !p->IsBusy()) return p;
            p = p->next;
        }
        return p;
    }
};
SIZE_CHECK(TireTrackSet, 0x50);
OFFSET_CHECK(TireTrackSet, material, 0x0C);
OFFSET_CHECK(TireTrackSet, textureSet, 0x3C);
OFFSET_CHECK(TireTrackSet, pieces, 0x40);

// The track that one wheel or one foot is leaving. Name from its use and from "TireTrack".
class TireTrack {
public:
    GP(TireTrackSet) set;
    GP(PooledTireTrack) piece;      // 0x04, 0 while it does not touch the ground
    Vec3f lastPos;                  // 0x08
    Vec3f lastDir;                  // 0x14
    F32 length;                     // 0x20, since the last pair of points
    F32 halfWidth;                  // 0x24

    // Sizes for all tracks
    static F32 segmentLength;       // of a segment, the way between two pairs of points
    static F32 minStepSq;           // square of the smallest movement that changes a track
    static F32 height;              // above the ground

    TireTrack(TireTrackSet* set);                                       // 0x802F5A80
    void SetWidth(float w) { halfWidth = w * 0.5f; }
};
SIZE_CHECK(TireTrack, 0x28);
OFFSET_CHECK(TireTrack, halfWidth, 0x24);

// All tire tracks. Name descriptive.
struct TireTrackMgr {
    NodePool<PooledTireTrack> pool;
    S32 maxPieces;                  // 0x10
    S32 piecesLeft;                 // 0x14
    U32 serial;                     // 0x18
    RingRef<TireTrackSet> sets;     // 0x1C
    F32 unk_24;
    S32 enabled;                    // 0x28

    TireTrackMgr();
    ~TireTrackMgr();
};
SIZE_CHECK(TireTrackMgr, 0x2C);
OFFSET_CHECK(TireTrackMgr, sets, 0x1C);

class GroundDecalMgr;

// A decal: a model that lies on the ground, such as a footprint.
struct GroundDecal : Instance {
    InstanceInfo ownInfo;           // 0xB0
    F32 startTime;                  // 0xF0
    GP(GroundDecal) prev;           // 0xF4
    GP(GroundDecal) next;           // 0xF8
    S32 unk_FC;

    // One step of fading out, which takes a second.
    void Fade(float dt)
    {
        if (alpha > 0.0f) {
            alpha -= dt;
            if (!(alpha >= 0.0f)) alpha = 0.0f;
        }
    }
};
SIZE_CHECK(GroundDecal, 0x100);
OFFSET_CHECK(GroundDecal, startTime, 0xF0);
OFFSET_CHECK(GroundDecal, next, 0xF8);

// GroundDecalSet::flags
enum { kDecalsExpire = 0x1 };       // they disappear with time

// Decals of one kind. Name from the recovered function names.
class GroundDecalSet {
public:
    GP(GroundDecalMgr) mgr;
    F32 fadeTime;                   // 0x04
    F32 holdTime;                   // 0x08
    F32 alpha;                      // 0x0C
    S32 model;                      // 0x10, index from GroundDecalMgr__LoadDecalModel
    F32 scaleX, scaleZ;             // 0x14
    F32 rayHeight;                  // 0x1C, the ground is searched from this height
    F32 groundOffset;               // 0x20
    F32 angleVar;                   // 0x24, degrees
    U16 maxDecals;                  // 0x28
    U32 flags;                      // 0x2C
    U16 count;                      // 0x30
    PoolList<GroundDecal> decals;   // 0x34
    GP(GroundDecalSet) prev;        // 0x54
    GP(GroundDecalSet) next;        // 0x58

    ~GroundDecalSet();                                                  // 0x802EAA4C

    void SetTimes(float hold, float fade)
    {
        holdTime = hold;
        fadeTime = fade;
    }
};
SIZE_CHECK(GroundDecalSet, 0x5C);
OFFSET_CHECK(GroundDecalSet, model, 0x10);
OFFSET_CHECK(GroundDecalSet, count, 0x30);
OFFSET_CHECK(GroundDecalSet, decals, 0x34);
OFFSET_CHECK(GroundDecalSet, next, 0x58);

// All ground decals and their models. Name from the recovered function names.
class GroundDecalMgr {
public:
    Array<ModelRef> models;
    List<GroundDecalSet> sets;      // 0x18
};
SIZE_CHECK(GroundDecalMgr, 0x28);
OFFSET_CHECK(GroundDecalMgr, sets, 0x18);

// Model of a ground shadow, "miscobj\shadow" or "miscobj\sqarshad". Name descriptive.
struct GroundShadowModel : ModelRef {
    GP(GroundShadowModel) prev;     // 0x08
    GP(GroundShadowModel) next;
};
SIZE_CHECK(GroundShadowModel, 0x10);

// GroundShadow::mode
enum {
    kShadowFollows = 0,
    kShadowPlaceOnce = 1,           // stays where the next update puts it
    kShadowPlaced = 2
};

// Shadow of an actor: a model that is laid on the ground below it. Name descriptive.
struct GroundShadow : Instance {
    typedef void (*UpdateFunc)(GroundShadow* self, float distSq);

    InstanceInfo ownInfo;           // 0xB0
    GP(GroundShadowModel) source;   // 0xF0
    S32 hidden;                     // 0xF4
    F32 lift;                       // 0xF8, above the ground
    Vec3f scale;                    // 0xFC
    const Vec3f* pos;               // 0x108, of the owner
    const Mtx33* rot;               // 0x10C
    S32 hasOffset;                  // 0x110
    Vec3f offset;                   // 0x114, in the space of the owner
    F32 strength;                   // 0x120
    F32 heightFade;                 // 0x124, from the height of the owner when the shadow was placed
    const F32* ownerAlpha;          // 0x128, may be 0
    F32 fade;                       // 0x12C
    F32 fadeRate;                   // 0x130, per second, 0 when no fade runs
    F32 fadeTarget;                 // 0x134
    S32 mode;                       // 0x138
    Vec3f up;                       // 0x13C, normal of the ground
    S32 framesLeft;                 // 0x148, without ground until it is hidden
    F32 viewDistSq;                 // 0x14C, 0 for any distance
    F32 heightFadeStart;            // 0x150
    F32 heightFadeScale;            // 0x154, 1 / length of the fade, 0 for none
    F32 distFadeStart;              // 0x158
    F32 distFadeScale;              // 0x15C
    F32 rayHeight;                  // 0x160, the ground is searched from this height above the owner
    S32 onActors;                   // 0x164, falls on actors too
    GP(IgnoreList) ignored;         // 0x168
    UpdateFunc update;              // 0x16C
    GP(GroundShadow) prev;          // 0x170
    GP(GroundShadow) next;

    int IsFadeDone() const { return fadeRate < 0.0f ? fade <= fadeTarget : fade >= fadeTarget; }
};
SIZE_CHECK(GroundShadow, 0x178);
OFFSET_CHECK(GroundShadow, scale, 0xFC);
OFFSET_CHECK(GroundShadow, ownerAlpha, 0x128);
OFFSET_CHECK(GroundShadow, up, 0x13C);
OFFSET_CHECK(GroundShadow, rayHeight, 0x160);

// All ground shadows and their models. Name descriptive.
struct GroundShadowMgr {
    List<GroundShadowModel> models;
    List<GroundShadow> shadows;     // 0x10

    GroundShadowMgr();                                                  // 0x802E7ECC
    ~GroundShadowMgr();                                                 // 0x802E7EFC
};
SIZE_CHECK(GroundShadowMgr, 0x20);

// Settings of one layer of a sprite effect. The names are the original ones: Sprite%d_NAME.
struct SpriteEffectLayer {
    S32 TextureIndex;
    S32 Count;
    F32 RandRadius;                 // 0x08
    F32 Duration;                   // 0x0C
    F32 ScaleAttackTime, ScaleSustainTime; // 0x10, parts of the duration
    F32 InitialScale, SustainScale, FinalScale; // 0x18
    F32 AlphaAttackTime, AlphaSustainTime; // 0x24
    F32 InitialAlpha, SustainAlpha, FinalAlpha; // 0x2C
    F32 VelAdj;                     // 0x38
    S32 AlphaBlendFunc;             // 0x3C
    F32 InitialRotation, InitialRotationRandomness; // 0x40, degrees
    F32 RotationSpeed, RotationSpeedRandomness; // 0x48
};
SIZE_CHECK(SpriteEffectLayer, 0x50);
OFFSET_CHECK(SpriteEffectLayer, VelAdj, 0x38);

// Sprites on the water, such as ripples: three layers that start together. The settings are the values of a
// SpriteEffectVars (game/variables.h). Name descriptive.
struct SpriteEffectSettings {
    SpriteEffectLayer layers[3];
};
SIZE_CHECK(SpriteEffectSettings, 0xF0);
struct SpriteEffect {
    GP(SpriteEffectSettings) settings;

    SpriteEffect(const char* name, const char* extension);
    ~SpriteEffect();
};
SIZE_CHECK(SpriteEffect, 0x4);

// Kinds of splashes, for SplashSpawner__Spawn.
enum {
    kSplashBig = 0,
    kSplashTak = 1,
    kSplashSmall = 2,
    kSplashLog = 3                  // only particles
};

// Makes the splashes of what falls into the water (CWorld::splashes). It has no state. Name descriptive.
struct SplashSpawner {
    char unused;

    SplashSpawner();                                                    // 0x8008871C
    ~SplashSpawner();                                                   // 0x80088720
};
SIZE_CHECK(SplashSpawner, 0x1);

// Settings of the napalm blobs, the values of a NapalmBlobVars (game/variables.h). The names are the original ones.
struct NapalmBlobSettings {
    F32 fStickiness;
    F32 fElasticity;
    F32 fTimeConstant;
    F32 fGravity;                   // 0x0C
    F32 fAlpha;
    F32 fLifetime;                  // 0x14
    F32 fShrinkTime;                // 0x18
};
SIZE_CHECK(NapalmBlobSettings, 0x1C);

// NapalmBlob::kind
enum {
    kNapalmFuel = 0,                // an explosion lights it
    kNapalmPuddle = 1               // counts for NapalmManager__IsInPuddle
};

// NapalmBlob::flags
enum {
    kNapalmStuck = 0x1,
    kNapalmHasInstance = 0x4,       // the instance is in the scene
    kNapalmTouched = 0x8            // met another blob in this frame
};

class NapalmManager;

// A drop of napalm that sticks where it lands, joins others and burns. Name after "napalmblob" and NapalmBlobVars.
struct NapalmBlob {
    GP(NapalmBlob) prev;
    GP(NapalmBlob) next;
    GP(NapalmBlobSettings) settings; // 0x08
    Vec3f pos;                      // 0x0C
    Vec3f vel;                      // 0x18
    char unk_24[0xC];
    Vec3f normal;                   // 0x30, of the surface it is on
    char unk_3C[0x18];
    Mtx44 rot;                      // 0x54
    char unk_94[4];
    Vec3f scale;                    // 0x98
    F32 size;                       // 0xA4
    F32 sizeSpeed;                  // 0xA8
    F32 fuse;                       // 0xAC, explodes at 0 when it was more
    F32 lifetime;                   // 0xB0, then it shrinks
    F32 flyTime;                    // 0xB4, disappears at 0 when it was not
    F32 pulse;                      // 0xB8, amplitude
    F32 pulseAngle;                 // 0xBC
    F32 pulseBase;                  // 0xC0
    U32 emitter;                    // 0xC4, handle of the smoke
    U8 kind;                        // 0xC8
    char unk_C9[3];
    S32 canBurn;                    // 0xCC, otherwise it gives off steam when it is lit
    U32 flags;                      // 0xD0
    Instance instance;              // 0xD4
    InstanceInfo info;              // 0x184
    GP(NapalmManager) mgr;          // 0x1C4

    ~NapalmBlob();                                                      // 0x80081634
    void Grow(float s)
    {
        float n = s * 0.1f + size;
        if (!(n <= 0.2f)) n = 0.2f;
        size = n;
    }
};
SIZE_CHECK(NapalmBlob, 0x1C8);
OFFSET_CHECK(NapalmBlob, normal, 0x30);
OFFSET_CHECK(NapalmBlob, rot, 0x54);
OFFSET_CHECK(NapalmBlob, size, 0xA4);
OFFSET_CHECK(NapalmBlob, kind, 0xC8);
OFFSET_CHECK(NapalmBlob, instance, 0xD4);
OFFSET_CHECK(NapalmBlob, mgr, 0x1C4);

// All napalm blobs, vtable 0x80368778. Name descriptive.
class NapalmManager : public EventHandler {
public:
    PoolList<NapalmBlob> blobs;     // 0x1C
    GP(Sfx3DPlayer) sfx;            // 0x3C, sound group "Napalm"
    S32 ready;                      // 0x40, the model is loaded

    NapalmManager();                                                    // 0x80082AB4
    virtual ~NapalmManager();                                           // slot 0, 0x80082D90
    virtual void HandleEvent(int id, void* data, CActor* sender);       // slot 1, 0x80083BE0
};
SIZE_CHECK(NapalmManager, 0x44);
OFFSET_CHECK(NapalmManager, blobs, 0x1C);
OFFSET_CHECK(NapalmManager, sfx, 0x3C);

extern "C" {
extern EffectHandleMgr gScreenQuads;
extern SwooshMgr gSwooshMgr;
extern GP(TireTrackMgr) gTireTracks;
extern GP(GroundDecalMgr) gGroundDecals;
extern GP(GroundShadowMgr) gShadows;
}

#endif
