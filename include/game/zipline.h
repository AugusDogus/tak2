#ifndef GAME_ZIPLINE_H
#define GAME_ZIPLINE_H
// Zip lines and the ropes that they hang.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/geom.h"
#include "game/chain.h"
#include "game/simple.h"

// Position and velocity of the load under a zip line, across it and up (descriptive name).
struct ZiplineSwing {
    Vec2f pos;
    Vec2f vel;                      // 0x08
};
SIZE_CHECK(ZiplineSwing, 0x10);

// Rope of a zip line, at 0x410 of CZipline: hangs between two points and sags under a load that swings on it
// (descriptive name; the settings are the values of "zipline_info"). vtable 0x803686E0
class ZiplineChain : public BoneChain {
public:
    F32 maxSag;                     // 0x38 1.2 times the setting
    F32 maxSagStart;                // 0x3C the sag grows up to this part of the rope
    F32 maxSagEnd;                  // 0x40 and shrinks after this one
    F32 springRate;                 // 0x44 weight of the load by the sag it causes
    F32 tautness;                   // 0x48 setting that nothing reads
    F32 damping;                    // 0x4C the same
    F32 obbWidth;                   // 0x50 half of the setting
    F32 sagLimit;                   // 0x54 at the place of the load
    F32 taperStartSq;               // 0x58 squared, 5/6 of the limit
    F32 loadPos;                    // 0x5C 0 to 1 along the rope
    F32 loadMass;                   // 0x60 0 without a load
    ZiplineSwing swing;             // 0x64
    F32 sag;                        // 0x74 length of swing.pos
    F32 swingAngle;                 // 0x78 radians, 0 straight down
    GP(Vec3f) rest;                 // 0x7C the links without a load
    ZiplineSwing prevSwing;         // 0x80
    Segment line;                   // 0x90 from the start to the end of the rope
    F32 length;                     // 0xA8
    F32 yaw;                        // 0xAC
    Vec2f push;                     // 0xB0 of the player
    U32 moving : 1;                 // 0xB8 simulated: a load hangs on the rope or it still swings
    U32 pushStalled : 1;
    U32 nearLimit : 1;
    U32 unk_B8 : 29;
    F32 transferPoint;              // 0xBC 0 to 1 along the rope, 0 for none
    U32 indicator;                  // 0xC0 effect at the transfer point; id of an Emitter
    Vec3f transferPos;              // 0xC4

    ZiplineChain();                                             // 0x800AEB94
    virtual ~ZiplineChain();                                    // slot 0, 0x800AEBDC
    virtual int ClearBones();                                   // slot 1, 0x800AEC4C

    void SetMaxSag(float v) { maxSag = v * 1.2f; }
    void SetMaxSagStart(float v) { maxSagStart = v; }
    void SetMaxSagEnd(float v) { maxSagEnd = v; }
    void SetTautness(float v) { tautness = v; }
    void SetDamping(float v) { damping = v; }
    void SetObbWidth(float v) { obbWidth = v; }
    void SetTransferPoint(float v) { transferPoint = v; }
    void SetMoving(int v) { moving = v; }
    void SetPushStalled(int v) { pushStalled = v; }
    void SetNearLimit(int v) { nearLimit = v; }
    float MaxSag() const { return maxSag; }
    float ObbWidth() const { return obbWidth; }
    float Yaw() const { return yaw; }
    const Vec3f& Start() const { return line.a; }
    const Vec3f& End() const { return line.b; }
};
SIZE_CHECK(ZiplineChain, 0xD0);
OFFSET_CHECK(ZiplineChain, loadPos, 0x5C);
OFFSET_CHECK(ZiplineChain, rest, 0x7C);
OFFSET_CHECK(ZiplineChain, line, 0x90);
OFFSET_CHECK(ZiplineChain, push, 0xB0);
OFFSET_CHECK(ZiplineChain, transferPoint, 0xBC);

// A cable to slide along. The type name is original, the C by analogy; settings: zipline_info.
class CZipline : public CSimple {
public:
    S32 pitch;                      // 0x40C, string of the guitar chord it plays, -1: none; Setup never sets another value
    ZiplineChain chain;             // 0x410
    Mtx33 boxRotation;              // 0x4E0
    U32 level : 1;                  // 0x504, both ends are at the same height
    U32 unk_504 : 31;

    CZipline();                                                         // 0x800AD730
    virtual const char* GetTypeName();                                  // slot 4, 0x800B1620
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800AE88C
    virtual ~CZipline();                                                // slot 6, 0x80183DF8
    virtual void UpdateModel();                                           // slot 12, 0x80183E60
    virtual void PreUpdate();                                           // slot 14, 0x800AE5F8
    virtual void PostUpdate();                                           // slot 16, 0x800AE840
    virtual void BeginStep();                               // slot 25, 0x800AE7B0
    virtual void Move(F32 dt);                               // slot 26, 0x800AE7E0
    virtual void EndStep(F32 dt);                               // slot 27, 0x800AE810
    virtual int Setup();                                           // slot 45, 0x800AD794
};
SIZE_CHECK(CZipline, 0x508);
OFFSET_CHECK(CZipline, chain, 0x410);
OFFSET_CHECK(CZipline, boxRotation, 0x4E0);
#ifdef UNIT_COPIES       // see game/unit.h
inline CZipline::~CZipline() {}
inline void CZipline::UpdateModel() { forceFirstFrame = 0; }
#endif

extern "C" {
extern S32 gZiplineChord;                        // chord that the next zipline plays, 0 to 3
}

#endif
