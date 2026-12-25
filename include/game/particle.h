#ifndef GAME_PARTICLE_H
#define GAME_PARTICLE_H
// Particles, their emitters and the libraries that define them, and the wind and other forces that act on them.
#include "port/types.h"
#include "game/check.h"
#include "game/array.h"
#include "game/list.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/geom.h"

class Path;
struct Emitter;
struct Particle;

enum {
    kParticleLibraries = 20,        // also the result of ParticleMgr__FindLibrary for a library that is not loaded
    kParticleHideBoxes = 5,
    kMaxQuads = 200                 // in one set of vertex buffers
};

// Numbers of the groups of emitters (ParticleMgr::nextGroup) and of forces (WindMgr::nextGroup).
enum {
    kFirstGroup = 0x9000,
    kLastGroup = 0x9FFF
};

// A value over the life of a particle (0 to 1): a cubic, linear pieces, a straight line or a constant. Name descriptive.
struct ParticleCurve {
    enum { kCubic, kPieces, kLine, kConstant };
    struct Knot { F32 time, value; };

    F32 start;                      // 0x00
    Knot mid[2];                    // 0x04
    F32 end;                        // 0x14
    F32 max, min;                   // 0x18
    U8 type;                        // 0x20
    char unk_21[3];
};
SIZE_CHECK(ParticleCurve, 0x24);
OFFSET_CHECK(ParticleCurve, type, 0x20);

// ParticleFollowUp::flags
enum {
    kFollowUpUsed = 0x1,
    kFollowUpMask = 0xC0,           // how the particles of the effect start:
    kFollowUpPlain = 0,
    kFollowUpReflected = 0x40,      // along the reflected velocity
    kFollowUpFixed = 0x80,          // with kParticleFixed: they stay where they are
    kFollowUpAhead = 0xC0           // along the velocity
};

// An effect that a particle starts when it hits something or dies. Name descriptive.
struct ParticleFollowUp {
    U16 effect;
    U8 flags;
    U8 speed;                       // of the particle's speed, 255 is 4
};
SIZE_CHECK(ParticleFollowUp, 0x4);

// Curves of a ParticleDef and of a SwooshDef.
enum {
    kCurveWidth, kCurveHeight, kCurveRed, kCurveGreen, kCurveBlue, kCurveAlpha, kCurveCount
};

// ParticleDef::collide
enum {
    kCollideHitMask = 0x3,          // tested with ParticleMgr::collide: bit 0 the world, bit 1 actors
    kCollideWater = 0x4,            // dies in water
    kCollideSplash = 0x8,           // and makes a splash there, only in a WaterPool
    kCollideFloat = 0x10            // stays on the water
};

// ParticleDef::flags
enum {
    kParticleDefDirFromVelocity = 0x1,          // Particle::dir follows the velocity
    kParticleDefCameraSpace = 0x4,              // position and velocity are given in camera space
    kParticleDefVaryFps = 0x10,                 // a new texture interval for each texture
    kParticleDefSquare = 0x20,                  // the height is the width
    kParticleDefRandomRotation = 0x40,
    kParticleDefRandomTexture = 0x80,           // starts with any of its textures
    kParticleDefAlongVelocity = 0x200,          // is drawn along its velocity
    kParticleDefDepthWrite = 0x400,
    kParticleDefNormal = 0x800,                 // the normal of the quad is worked out, but nothing uses it
    kParticleDefNoForces = 0x1000,
    kParticleDefUnseen = 0x2000,                // lives on while it is not seen
    kParticleDefForceMask3 = 0x4000,            // is moved by the forces of mask 3, not only of mask 1
    kParticleDefAlphaTest = 0x8000,
    kParticleDefAdditive = 0x10000,
    kParticleDefDrawMask = 0x18C00,             // particles that differ in one of these bits are not drawn together
    kParticleDefFlatSpread = 0x20000,           // spreads in the plane across the direction
    kParticleDefHitStopsSpin = 0x40000,
    kParticleDefHitStopsTexture = 0x80000,
    kParticleDefRandomOrbitAngle = 0x100000,
    kParticleDefNoQuad = 0x200000,              // is not drawn
    kParticleDefFacingMask = 0xC00000,          // how the quad is turned; 0 or both bits: it faces the camera
    kParticleDefFaceFree = 0x400000,            // by its velocity, or by its direction and rotation
    kParticleDefFaceUp = 0x800000,              // lies flat, turns about the y axis; tilted only with kParticleDefAlongVelocity
    kParticleDefTextureMask = 0x3000000,        // at the last texture:
    kParticleDefTextureLoop = 0,
    kParticleDefTextureBackAndForth = 0x1000000,
    kParticleDefTextureStop = 0x2000000,
    kParticleDefColorCurves = 0x4000000,        // a curve for each of red, green and blue; otherwise the red one blends two colours
    kParticleDefHitMask = 0x18000000,           // when it hits something:
    kParticleDefHitDie = 0,
    kParticleDefHitBounce = 0x8000000,
    kParticleDefHitStick = 0x10000000,
    kParticleDefHitSlowDown = 0x18000000,
    kParticleDefEmitterNoAim = 0x20000000,      // its emitter does not get the velocity as direction
    kParticleDefOrbitMask = 0xC0000000,         // plane of the orbit:
    kParticleDefOrbitCamera = 0,
    kParticleDefOrbitGround = 0x40000000,
    kParticleDefOrbitVelocity = 0x80000000      // across the velocity
};

// Definition of a particle in a library (section 0x65). The values are packed: a variance of 255 stands for the
// whole value (Particle__RandomizeFloat). Name descriptive.
struct ParticleDef {
    S32 unk_000;
    U8 fps, fpsVar;                 // 0x004
    U8 life, lifeVar;               // 0x006, 255 is 30 seconds
    S8 dir[3];                      // 0x008
    U8 bounce;                      // 0x00B, 255 is 4
    U16 firstTexture, lastTexture;  // 0x00C
    U16 width, height;              // 0x010, 65535 is 100
    U8 widthVar, heightVar;         // 0x014
    U8 heightCurve;                 // 0x016
    U8 collide;                     // 0x017
    S16 batch;                      // 0x018, only particles with the same number are drawn together
    U16 radius;                     // 0x01A, how far it gets from its origin, 65535 is 500, 0 for no limit
    U8 radiusVar;                   // 0x01C
    char unk_01D[3];
    Vec3f pos;                      // 0x020
    U16 spread;                     // 0x02C, 65535 is 10
    char unk_02E[2];
    F32 speed;                      // 0x030
    U8 speedVar;                    // 0x034
    U8 cone, coneVar;               // 0x035
    char unk_037;
    Vec3f spin;                     // 0x038
    U8 spinVar;                     // 0x044
    char unk_045[3];
    F32 gravity, drag, spinDrag;    // 0x048
    U32 flags;                      // 0x054
    ParticleCurve curves[kCurveCount]; // 0x058
    F32 colorEnd[3];                // 0x130, colour where the red curve is 1
    F32 colorStart[3];              // 0x13C, colour where it is 0
    U16 emitter;                    // 0x148, emitter that follows the particle, 0xFFFF for none
    U8 orbitRadius;                 // 0x14A, 255 is 10
    S8 orbitRadiusSpeed;            // 0x14B, 127 is 5
    S16 orbitSpeed;                 // 0x14C, 32767 is 200
    U8 orbitRadiusVar, orbitRadiusSpeedVar, orbitSpeedVar; // 0x14E
    char unk_151;
    U16 followUpCount;              // 0x152
    U16 deathFollowUp;              // 0x154, index of the one for the death of the particle
    ParticleFollowUp followUps[1];  // 0x156, for a hit: by the type of the surface
};
OFFSET_CHECK(ParticleDef, firstTexture, 0x0C);
OFFSET_CHECK(ParticleDef, radius, 0x1A);
OFFSET_CHECK(ParticleDef, speed, 0x30);
OFFSET_CHECK(ParticleDef, flags, 0x54);
OFFSET_CHECK(ParticleDef, curves, 0x58);
OFFSET_CHECK(ParticleDef, emitter, 0x148);
OFFSET_CHECK(ParticleDef, followUps, 0x156);

// Definition of an effect in a library (section 0x66): particles that are spawned together. Name descriptive.
struct ParticleEffectDef {
    enum { kItemUnused = 0x2 };     // Item::flags
    struct Item {
        GP(ParticleDef) particle;   // 0x00, an index until ParticleLibrary__ResolveDefs
        F32 delay;                  // 0x04, before the first one
        F32 duration;               // 0x08
        U8 count;                   // 0x0C
        U8 flags;                   // 0x0D
        char unk_0E[2];
    };
    S32 count;
    Item items[1];                  // 0x04
};
SIZE_CHECK(ParticleEffectDef, 0x14);

// EmitterDef::flags
enum {
    kEmitterDefVarySize = 0x1,      // for each effect, otherwise once for the emitter
    kEmitterDefVaryInterval = 0x2,
    kEmitterDefNeedsSpeed = 0x4     // only when moving
};

// Definition of an emitter in a library (section 0x64). Name descriptive.
struct EmitterDef {
    U16 effect;
    U8 type;                        // 0x02, EmitterType
    U8 size, sizeVar;               // 0x03, 255 is 10
    U8 flags;                       // 0x05
    U8 distInterval;                // 0x06, 255 is 10
    U8 orbitRadius;                 // 0x07, 255 is 50
    S16 orbitSpeed;                 // 0x08, 32767 is 10000 degrees
    U16 radius;                     // 0x0A, 65535 is 1000, like the next two
    U16 nearDist, farDist;          // 0x0C
    U16 interval;                   // 0x10, 65535 is 100 seconds
    U8 intervalVar;                 // 0x12
    U8 velScale, inheritScale;      // 0x13, percent, see Emitter
    U8 life, lifeVar;               // 0x15, 255 is 30 seconds
    U8 boxSize;                     // 0x17, 255 is 10
    U16 fadeStart, fadeNear, fadeFar; // 0x18, 65535 is 1000
    U8 scaleNear, scaleFar;         // 0x1E, 255 is 10
};
SIZE_CHECK(EmitterDef, 0x20);

// Particle::flags. The bits kParticleAnimate* are set while the curve of the value is not constant.
enum {
    kParticlePending = 0x1,         // not updated yet in this frame
    kParticleSpins = 0x2,
    kParticleAlongVelocity = 0x4,
    kParticleAnimateRed = 0x8,
    kParticleAnimateGreen = 0x10,
    kParticleAnimateBlue = 0x20,
    kParticleAnimateAlpha = 0x40,
    kParticleAnimateWidth = 0x80,
    kParticleAnimateHeight = 0x100,
    kParticleAnimateTexture = 0x200,
    kParticleSkip = 0x400,          // not to be drawn, or drawn already
    kParticleSeen = 0x800,
    kParticleView0 = 0x1000,        // drawn only in this view; the next three bits are for views 1 to 3
    kParticleViewMask = 0xF000,
    kParticleFixed = 0x10000,       // does not move by its velocity
    kParticleInBox = 0x20000,       // dies when the box of its emitter has left its origin
    kParticleInRadius = 0x40000,    // dies when it is farther than radiusSq from its origin
    kParticleNew = 0x80000,         // not updated yet
    kParticleHasDir = 0x100000,
    kParticleKeepsYaw = 0x200000,   // was drawn along its velocity until that had no vertical part
    kParticleSettles = 0x400000,    // gets kParticleKeepsYaw when it no longer moves up or down
    kParticleUnderWater = 0x800000, // dies at the surface, by its radius
    kParticleOnPath = 0x1000000,
    kParticleRealTime = 0x2000000   // is not slowed down with the game
};

// A particle. Name from the recovered function names.
struct Particle {
    union {
        U32 id;                     // 0x00
        struct { S16 index; U16 serial; };
    };
    U32 flags;                      // 0x04
    S32 library;                    // 0x08
    GP(ParticleDef) def;            // 0x0C
    Vec3f pos;                      // 0x10
    Vec3f vel;                      // 0x1C
    F32 life, invLife;              // 0x28
    F32 delay;                      // 0x30, before it appears
    F32 speed;                      // 0x34
    Vec3f rot;                      // 0x38
    Vec3f spin;                     // 0x44
    F32 firstStep;                  // 0x50, replaces the frame time once when not negative
    F32 sizeScale, alphaScale, colorScale; // 0x54
    GP(const Vec3f) target;         // 0x60, it flies to this point
    Vec3f dir;                      // 0x64
    union {                         // 0x70
        F32 radiusSq;
        GP(Path) path;              // with kParticleOnPath
        GP(Emitter) emitter;        // with kParticleInBox
    };
    Vec3f origin;                   // 0x74, where it started, or the offset from the path
    F32 pathDist;                   // 0x80
    F32 orbitRadius, orbitRadiusSpeed; // 0x84
    F32 orbitAngle, orbitSpeed;     // 0x8C
    Vec2f size;                     // 0x94, half of the width and of the height
    F32 fullWidth, fullHeight;      // 0x9C, size where the curves are 1, halves too
    U8 color[4];                    // 0xA4
    U16 texture;                    // 0xA8
    S8 textureStep;                 // 0xAA
    char unk_AB;
    F32 textureTime, textureInterval; // 0xAC
    union {                         // 0xB4, handle of the emitter that follows it
        U32 child;
        struct { U16 childIndex; U16 childSerial; };
    };
    GFN(void, onFree, (void*, unsigned)); // 0xB8
    GP(void) onFreeArg;             // 0xBC
    GP(Particle) prev;              // 0xC0
    GP(Particle) next;              // 0xC4
};
SIZE_CHECK(Particle, 0xC8);
OFFSET_CHECK(Particle, pos, 0x10);
OFFSET_CHECK(Particle, delay, 0x30);
OFFSET_CHECK(Particle, firstStep, 0x50);
OFFSET_CHECK(Particle, dir, 0x64);
OFFSET_CHECK(Particle, origin, 0x74);
OFFSET_CHECK(Particle, size, 0x94);
OFFSET_CHECK(Particle, color, 0xA4);
OFFSET_CHECK(Particle, child, 0xB4);
OFFSET_CHECK(Particle, next, 0xC4);

// Particles are not spawned in front of any of these planes. Name descriptive.
struct ParticlePlanes {
    struct Item { Vec3f normal; F32 dist; };
    S32 count;
    Item items[1];
};

// Emitter::flags, low three bits
enum EmitterType {
    kEmitterPoint,
    kEmitterOrbit,
    kEmitterWake,                   // against the velocity
    kEmitterWakePair,               // to both sides of the velocity
    kEmitterOrbit4,                 // as kEmitterOrbit, but without `aim`
    kEmitterBox,                    // fills a box around the anchor
    kEmitterFade                    // fades and scales with the distance to the camera
};
enum {
    kEmitterTypeMask = 0x7,
    kEmitterLiveDir = 0x8,          // reads *aim for each particle
    kEmitterOwnPos = 0x10,          // anchored to its own position
    kEmitterNeedsSpeed = 0x20,      // silent while *vel is slow
    kEmitterActive = 0x40,
    kEmitterLocked = 0x80,          // Emitter__Activate and Emitter__Deactivate have no effect
    kEmitterRestart = 0x100,
    kEmitterOwnsPlanes = 0x200,
    kEmitterBoxMoved = 0x400,       // in this frame; nothing reads it
    kEmitterFillBox = 0x800,
    kEmitterView0 = 0x1000,         // as kParticleView0
    kEmitterOnParticle = 0x10000,   // follows the orbit of its particle
    kEmitterAlways = 0x20000,       // runs while ParticleMgr::suspended
    kEmitterVisible = 0x40000,
    kEmitterOnce = 0x80000,
    kEmitterRealTime = 0x100000
};

// An emitter of particle effects. Name from the recovered function names; the scripts say ParticleEmitter.
struct Emitter {
    union {
        U32 id;                     // 0x000
        struct { S16 index; U16 serial; };
    };
    U32 flags;                      // 0x004
    S32 library;                    // 0x008
    U16 effect;                     // 0x00C
    GP(const Vec3f) anchor;         // 0x010
    Vec3f pos;                      // 0x014, *anchor with kEmitterOwnPos
    Vec3f boxPos;                   // 0x020, anchor for which the box was filled
    Vec3f prev;                     // 0x02C, position in the last frame
    Vec3f last;                     // 0x038, position of the last particle
    F32 lastTimer;                  // 0x044, minus the age of the last particle, never read
    GP(const Vec3f) vel;            // 0x048
    GP(const Vec3f) aim;            // 0x04C
    Vec3f dir;                      // 0x050
    F32 speed;                      // 0x05C
    F32 velScale, inheritScale;     // 0x060, factors of *vel: for the speed of a wake, and for what all particles get in addition
    F32 timer;                      // 0x068
    F32 interval;                   // 0x06C, seconds, 100 (kNoInterval) for none
    F32 distInterval;               // 0x070
    F32 orbitRadius;                // 0x074
    F32 orbitAngle, orbitSpeed;     // 0x078
    F32 radius;                     // 0x080, for the visibility
    F32 nearDist, farDist;          // 0x084, from the camera: full rate and none
    F32 life;                       // 0x08C
    F32 size;                       // 0x090
    S32 sizeVar;                    // 0x094
    F32 ownAlpha;                   // 0x098
    GP(F32) alpha;                  // 0x09C
    F32 ownColor;                   // 0x0A0
    GP(F32) color;                  // 0x0A4, points to ownColor, never read
    F32 baseInterval;               // 0x0A8, of a kEmitterBox: a tenth of the volume for each effect
    S32 intervalVar;                // 0x0AC
    GP(const Vec3f) axis;           // 0x0B0, of the orbit
    GP(Emitter) next;               // 0x0B4
    U16 group;                      // 0x0B8
    char unk_0BA[2];
    GP(const Mtx44) mtx;            // 0x0BC, turns the direction of the particles
    GP(const Vec3f) target;         // 0x0C0, of the particles
    GP(ParticlePlanes) planes;      // 0x0C4
    F32 boxSize;                    // 0x0C8, half of an edge
    F32 boxMaxY;                    // 0x0CC
    Aabb box;                       // 0x0D0
    Vec3f boxCarry;                 // 0x0E8, fraction of a particle left over for each axis
    GP(Particle) particle;          // 0x0F4, the one it follows
    F32 fadeStart, fadeNear;        // 0x0F8
    F32 scaleNear;                  // 0x100
    F32 fadeFar;                    // 0x104
    F32 scaleFar;                   // 0x108
    GP(Path) path;                  // 0x10C, of the particles

    unsigned Type() const { return flags & kEmitterTypeMask; }
    // Index of the only view that shows it, or -1.
    int View() const {
        if (flags & kEmitterView0) return 0;
        if (flags & (kEmitterView0 << 1)) return 1;
        if (flags & (kEmitterView0 << 2)) return 2;
        if (flags & (kEmitterView0 << 3)) return 3;
        return -1;
    }
};
SIZE_CHECK(Emitter, 0x110);
OFFSET_CHECK(Emitter, anchor, 0x10);
OFFSET_CHECK(Emitter, vel, 0x48);
OFFSET_CHECK(Emitter, timer, 0x68);
OFFSET_CHECK(Emitter, size, 0x90);
OFFSET_CHECK(Emitter, next, 0xB4);
OFFSET_CHECK(Emitter, planes, 0xC4);
OFFSET_CHECK(Emitter, box, 0xD0);
OFFSET_CHECK(Emitter, particle, 0xF4);
OFFSET_CHECK(Emitter, path, 0x10C);

// An effect to be spawned at the next ParticleMgr__FlushSpawnRequests. A pointer is 0 or points to the value before it.
struct ParticleSpawnRequest {
    GP(ParticleSpawnRequest) next;
    S32 library;                    // 0x04
    S32 effect;                     // 0x08
    Vec3f posValue;                 // 0x0C
    GP(Vec3f) pos;                  // 0x18
    Vec3f dirValue;                 // 0x1C
    GP(Vec3f) dir;                  // 0x28
    F32 speedValue;                 // 0x2C
    GP(F32) speed;                  // 0x30
    Vec3f velValue;                 // 0x34
    GP(Vec3f) vel;                  // 0x40, added to the velocity
    F32 age;                        // 0x44
    F32 size;                       // 0x48
    S32 view;                       // 0x4C, -1 for all
    F32 alpha;                      // 0x50
    F32 color;                      // 0x54
    U32 flags;                      // 0x58, Particle::flags
    GP(const Mtx44) mtx;            // 0x5C
    GP(const Vec3f) target;         // 0x60
    GP(ParticlePlanes) planes;      // 0x64
    GP(Emitter) box;                // 0x68
    GP(Path) path;                  // 0x6C
};
SIZE_CHECK(ParticleSpawnRequest, 0x70);
OFFSET_CHECK(ParticleSpawnRequest, pos, 0x18);
OFFSET_CHECK(ParticleSpawnRequest, vel, 0x40);
OFFSET_CHECK(ParticleSpawnRequest, flags, 0x58);

// Name of a definition and where it is. Each ParticleMgr::names array is sorted by name.
struct ParticleName {
    struct Place { U16 library, index; };

    GP(char) name;
    Place place;                    // 0x04

    void Set(char* n, Place p) { name = n; place = p; }
    ParticleName& operator=(const ParticleName& o) { Set(o.name, o.place); return *this; }
};
SIZE_CHECK(ParticleName, 0x8);

// Box in which the particles of a single view are hidden. Nothing in the game sets one up. Name descriptive.
struct ParticleHideBox {
    char unk_00[0x34];
    Vec3f center;                   // 0x34
    Vec3f halfEdges[3];             // 0x40
};
SIZE_CHECK(ParticleHideBox, 0x64);

// A flash that brightens or darkens the light on all particles for a time. Nothing in the game starts one. Name descriptive.
struct ParticleFade {
    S32 active;
    F32 ambient;                    // factor of the ambient light
    F32 light;                      // 0x08, factor of the other lights
    F32 fadeIn, fadeOut;            // times at which it is full and at which it starts to end
    F32 length;
    F32 time;
};
SIZE_CHECK(ParticleFade, 0x1C);

// Tests the way of a particle: position, last position, hit point, normal, type of the surface, and whether the world and actors count.
// It is Collision__CastSegment.
typedef int (*ParticleCollideFn)(const Vec3f* pos, const Vec3f* prev, Vec3f* hit, Vec3f* normal, S32* surface, int world, int actors);

// The particle system. Name from the recovered function names.
struct ParticleMgr {
    // Index into names and searchSizes.
    enum { kParticleNames, kEffectNames, kEmitterNames, kSwooshNames, kSwooshGeneratorNames, kNameKinds };
    // Values for the next call only, which clears them.
    struct Extra {
        GP(const Mtx44) mtx;
        GP(const Vec3f) target;
    };

    S32 particleCount;              // 0x000
    S32 emitterCount;               // 0x004
    S32 requestCount;               // 0x008
    GP(Particle) particles;         // 0x00C
    IntrusiveList freeParticles;            // 0x010
    IntrusiveList active[kParticleLibraries]; // 0x020
    IntrusiveList delayed[kParticleLibraries]; // 0x160
    GP(void) effectDefs[kParticleLibraries]; // 0x2A0, sections of the libraries, for dblGetItem
    GP(void) particleDefs[kParticleLibraries]; // 0x2F0
    GP(void) emitterDefs[kParticleLibraries]; // 0x340
    GP(void) swooshDefs[kParticleLibraries]; // 0x390
    GP(void) swooshGeneratorDefs[kParticleLibraries]; // 0x3E0
    GP(Emitter) emitters;           // 0x430
    SList freeEmitters;             // 0x434
    SList usedEmitters;             // 0x440
    GP(ParticleSpawnRequest) requests; // 0x44C
    SList freeRequests;             // 0x450
    SList usedRequests;             // 0x45C
    GP(GP(Particle)) order;         // 0x468, particles to update
    S32 orderCount;                 // 0x46C
    U16 nextSerial;                 // 0x470
    GP(Vec3f) quadPos;              // 0x474
    GP(Vec2f) quadTexCoord;         // 0x478
    GP(U32) quadColor;              // 0x47C
    S32 libraries[kParticleLibraries]; // 0x480, database handles
    GP(void) textureSets[kParticleLibraries]; // 0x4D0
    ParticleCollideFn collide;      // 0x520
    S32 groupsWrapped;              // 0x524
    U16 nextGroup;                  // 0x528, kFirstGroup to kLastGroup
    S32 enabled;                    // 0x52C
    S32 suspended;                  // 0x530, no new effects
    S32 paused;                     // 0x534
    F32 dt;                         // 0x538
    F32 realDt;                     // 0x53C
    GP(Array<ParticleName>) names[kNameKinds]; // 0x540
    S32 searchSizes[kNameKinds];    // 0x554, power of two above the count
    ParticleFade fade;              // 0x568
    Extra emitterExtra;             // 0x584
    Extra effectExtra;              // 0x58C
    Extra particleExtra;            // 0x594
    // While drawing. The first four are never read
    Mtx44 projection;               // 0x59C
    Vec3f eye;                      // 0x5DC, the last row of projection
    F32 eyeZ;                       // 0x5E8
    F32 lodScale;                   // 0x5EC, 100 / far clip distance
    S32 fog;                        // 0x5F0
    F32 fogStart, fogEnd, invFogDepth; // 0x5F4
    S32 activeCount;                // 0x600
    S32 drawnCount;                 // 0x604
    S32 updating;                   // 0x608

    Particle* GetParticle(unsigned id) { return &particles[id >> 16]; }
    Emitter* GetEmitter(unsigned id) { return &emitters[id >> 16]; }
};
SIZE_CHECK(ParticleMgr, 0x60C);
OFFSET_CHECK(ParticleMgr, active, 0x20);
OFFSET_CHECK(ParticleMgr, effectDefs, 0x2A0);
OFFSET_CHECK(ParticleMgr, emitters, 0x430);
OFFSET_CHECK(ParticleMgr, order, 0x468);
OFFSET_CHECK(ParticleMgr, nextSerial, 0x470);
OFFSET_CHECK(ParticleMgr, libraries, 0x480);
OFFSET_CHECK(ParticleMgr, collide, 0x520);
OFFSET_CHECK(ParticleMgr, enabled, 0x52C);
OFFSET_CHECK(ParticleMgr, names, 0x540);
OFFSET_CHECK(ParticleMgr, fade, 0x568);
OFFSET_CHECK(ParticleMgr, emitterExtra, 0x584);
OFFSET_CHECK(ParticleMgr, projection, 0x59C);
OFFSET_CHECK(ParticleMgr, fog, 0x5F0);
OFFSET_CHECK(ParticleMgr, updating, 0x608);

// Kinds of force. Names from the table of force names (0x803A8D30), which leaves kForceLift out.
enum ForceType {
    kForcePoint,                    // POINT_FORCE
    kForceGlobalWind,               // GLOBAL_WIND
    kForceVortexWind,               // VORTEX_WIND
    kForceWindGust,                 // WIND_GUST
    kForceLift,
    kForceField,                    // FORCEFIELD
    kForceRipple,                   // RIPPLE
    kForcePointMultiplier,          // POINT_MULTIPLIER
    kForcePointRotate               // POINT_ROTATE
};

// Force::flags
enum {
    kForceAffects1 = 0x1,           // the low bits are matched with the mask of WindMgr__ApplyForces
    kForceWorldSpace = 0x40,        // is not moved with the matrix of WindMgr__TransformForces
    kForcePending = 0x80,
    kForceEnabled = 0x200
};

// Common head of the forces. Each kind has its own data after it. Name after the table of force names.
struct Force {
    U8 recordType;                  // 2; a PooledMatrix has 7, an Oscillator 8. Never read
    U8 type;                        // 0x01, ForceType
    U16 flags;                      // 0x02
    union {
        U32 id;                     // 0x04
        struct { S16 index; U16 serial; };
    };
    U16 group;                      // 0x08
    char unk_0A[2];
};
SIZE_CHECK(Force, 0xC);

// Force at a point: 1 / distance, or, if it is radial, away from the point and equally strong everywhere.
struct PointForce : Force {
    Vec3f localPos, pos;            // 0x0C
    Vec3f vel, acc;                 // 0x24
    Vec3f localForce, force;        // 0x3C
    F32 lifetime;                   // 0x54, 0 for ever, as in all kinds
    U8 effects;                     // 0x58, 1 radial, 2 moves, 4 accelerates
};
OFFSET_CHECK(PointForce, effects, 0x58);

// Strength of the global wind, which can swing. Names of the settings of the level files where known.
struct WindSwing {
    Vec3f localVel;                 // 0x00
    Vec3f vel;                      // 0x0C
    Vec3f dir;                      // 0x18, times the speed of the wind
    F32 strength;                   // 0x24, second wave when not 0
    F32 sinAngle, sinAngleInc;      // 0x28
    F32 middle, amplitude;          // 0x30, from sinAngleMin and sinAngleMax
    F32 level;                      // 0x38
    F32 damping;                    // 0x3C, added to level each second: below 0 it fades
    F32 lifetime;                   // 0x40
    U8 effects;                     // 0x44, 1 swings, 2 fades, 4 fades after the lifetime
};
OFFSET_CHECK(WindSwing, effects, 0x44);
struct GlobalWind : Force {
    WindSwing swing;                // 0x0C
};

// Ring of wind that grows around a point. RippleForce has the same data. Names of the settings of the level files.
struct VortexWind : Force {
    Vec3f localPos, pos;            // 0x0C
    F32 radius;                     // 0x24, startRadius
    F32 range;                      // 0x28
    F32 radiusVelocity;             // 0x2C
    F32 radiusAcceleration;         // 0x30
    F32 amplitude;                  // 0x34
    F32 damping;                    // 0x38
    F32 lifetime;                   // 0x3C
    U8 effects;                     // 0x40
};
OFFSET_CHECK(VortexWind, effects, 0x40);
struct RippleForce : VortexWind {};

// Wind that blows inside a moving sphere, with breaks. Name from the level files, as are radius and delay; their "lifetime" is
// the duration.
struct WindGust : Force {
    Vec3f localPos;                 // 0x0C
    Vec3f vel, acc;                 // 0x18
    Vec3f strength;                 // 0x30
    Vec3f localForce;               // 0x3C, strength varied for this blow
    Vec3f pos, force;               // 0x48
    F32 radius, radiusSq;           // 0x60
    F32 delay, delayLeft;           // 0x68, blows when delayLeft is 0
    F32 duration, durationLeft;     // 0x70
    F32 lifetime;                   // 0x78
    U8 effects;                     // 0x7C, 1 moves, 2 accelerates, 8 the same in each frame and at each distance
};
OFFSET_CHECK(WindGust, radius, 0x60);
OFFSET_CHECK(WindGust, effects, 0x7C);

// Upward pull inside a cylinder. Name descriptive.
struct LiftForce : Force {
    Vec3f pos;                      // 0x0C
    F32 height;                     // 0x18
    char unk_1C[8];
    F32 radiusSq;                   // 0x24
};
OFFSET_CHECK(LiftForce, radiusSq, 0x24);

// Keeps everything out of a sphere.
struct ForceField : Force {
    GP(Vec3f) center;               // 0x0C
    char unk_10[0xC];
    Vec3f pos;                      // 0x1C
    F32 radius, radiusSq;           // 0x28
    F32 lifetime;                   // 0x30
};
OFFSET_CHECK(ForceField, lifetime, 0x30);

// Scales the velocity near a point.
struct PointMultiplier : Force {
    Vec3f localPos, pos;            // 0x0C
    Vec3f vel, acc;                 // 0x24
    F32 base, scale;                // 0x3C
    F32 radius, radiusSq;           // 0x44
    F32 lifetime;                   // 0x4C
    U8 effects;                     // 0x50, 1 moves, 2 accelerates
};
OFFSET_CHECK(PointMultiplier, effects, 0x50);

// Entry of the MatrixPool.
struct PooledMatrix {
    U8 recordType;                  // 7, as Force::recordType
    U8 unk_01;
    GP(PooledMatrix) next;          // 0x04
    GP(void) owner;                 // 0x08
    Mtx44 mtx;                      // 0x0C
};
SIZE_CHECK(PooledMatrix, 0x4C);
OFFSET_CHECK(PooledMatrix, mtx, 0xC);

// Turns the velocity near a point.
struct PointRotate : Force {
    Vec3f localPos, pos;            // 0x0C
    Vec3f vel, acc;                 // 0x24
    Vec3f angles;                   // 0x3C, degrees
    F32 radius, radiusSq;           // 0x48
    F32 lifetime;                   // 0x50
    GP(PooledMatrix) localRot;      // 0x54
    GP(PooledMatrix) rot;           // 0x58
    U8 effects;                     // 0x5C, 1 moves, 2 accelerates
};
OFFSET_CHECK(PointRotate, effects, 0x5C);

// Record of the pool of forces.
struct ForceEntry : Force {
    char data[0x78];                // 0x0C
    GP(ForceEntry) next;            // 0x84
};
SIZE_CHECK(ForceEntry, 0x88);

// All forces. Name from the recovered function names.
struct WindMgr {
    SList free;                     // 0x00
    SList used;                     // 0x0C
    GP(ForceEntry) entries;         // 0x18
    U16 nextSerial;                 // 0x1C
    S32 count;                      // 0x20
    S32 groupsWrapped;              // 0x24
    U16 nextGroup;                  // 0x28, kFirstGroup to kLastGroup
    GP(GP(ForceEntry)) active;      // 0x2C, work list
    S32 activeCount;                // 0x30
    GP(WindSwing) wind;             // 0x34, the last global wind

    ForceEntry* Get(unsigned id) { return &entries[id >> 16]; }
};
SIZE_CHECK(WindMgr, 0x38);
OFFSET_CHECK(WindMgr, entries, 0x18);
OFFSET_CHECK(WindMgr, active, 0x2C);

extern "C" {
extern ParticleMgr gParticleSystem;
extern WindMgr gWindMgr;
extern GP(ParticleHideBox) gParticleHideBoxes[kParticleHideBoxes];
extern Sphere gParticleBounds;         // bounds of the particle or emitter whose visibility is tested
}

#endif
