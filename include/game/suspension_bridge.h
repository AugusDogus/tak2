#ifndef GAME_SUSPENSION_BRIDGE_H
#define GAME_SUSPENSION_BRIDGE_H
// Hanging bridges.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/chain.h"
#include "game/model.h"
#include "game/simple.h"

// The four points of a cubic Bezier curve between the two ends of a suspension bridge (compare BezierCurve).
struct HangingCurve {
    Vec3f nearEnd;
    Vec3f nearInner;                // 0x0C
    Vec3f farInner;                 // 0x18
    Vec3f farEnd;                   // 0x24
};
SIZE_CHECK(HangingCurve, 0x30);

// One side of a suspension bridge: a curve whose inner points hang on the ends. The pairs of values belong to the
// near and the far end: angle and length of the arm from the end to its inner point.
struct BridgeCable {
    HangingCurve curve;
    F32 restAngle[2];               // 0x30
    F32 restLength[2];              // 0x38
    F32 angle[2];                   // 0x40
    F32 angleSpeed[2];              // 0x48
    F32 length[2];                  // 0x50
    F32 lengthSpeed[2];             // 0x58
    F32 goalAngle[2];               // 0x60
    F32 goalLength[2];              // 0x68
    F32 lastAngle[2];               // 0x70
    F32 lastAngleSpeed[2];          // 0x78
    F32 lastLength[2];              // 0x80
    F32 lastLengthSpeed[2];         // 0x88
};
SIZE_CHECK(BridgeCable, 0x90);
OFFSET_CHECK(BridgeCable, goalAngle, 0x60);

// Rest pose of a bridge model, shared by all bridges with the same number of boards.
struct BridgeModelInfo {
    S32 ready;
    U8 boardBones[16];              // 0x004
    Mtx44 boardMatrices[15];        // 0x014
    Vec3f boardPositions[15];       // 0x3D4
    Vec3f railOffsets[2][16];       // 0x488, from the deck to each rail at the posts
};
SIZE_CHECK(BridgeModelInfo, 0x608);
OFFSET_CHECK(BridgeModelInfo, railOffsets, 0x488);

// CSuspensionBridge::flags as a word
enum BridgeFlags {
    kBridgeMoving = 0x80000000,
    kBridgeWindy = 0x40000000,
    kBridgeLoadOnCable0 = 0x20000000
};

// A hanging bridge. The type name is original, the C by analogy; settings: suspension_bridge_info.
class CSuspensionBridge : public CSimple {
public:
    F32 loadPosition;               // 0x40C, 0 to 1 along the bridge
    GP(CActor) user;                // 0x410, the avatar on it
    GP(CActor) lastUser;            // 0x414, stepped off while it still moves
    Vec3f start;                    // 0x418
    Vec3f end;                      // 0x424
    Vec3f side;                     // 0x430
    F32 heading;                    // 0x43C
    S32 boardCount;                 // 0x440, 10 or 15
    F32 length;                     // 0x444
    BridgeCable cables[2];          // 0x448
    F32 sway;                       // 0x568
    F32 swaySpeed;                  // 0x56C
    F32 lastSway;                   // 0x570
    F32 lastSwaySpeed;              // 0x574
    S32 modelIndex;                 // 0x578
    GP(BridgeModelInfo) modelInfo;  // 0x57C
    F32 sagAngle;                   // 0x580, degrees, from the setting sag
    F32 sag;                        // 0x584
    GP(BoneChain) rails[2];         // 0x588, made of the bones "railb1".. and "raila1"..
    S32 postCount;                  // 0x590
    Bone userBone;                  // 0x594, carries the collision box of the rail beside the user
    BoneDef userBoneDef;            // 0x674
    F32 windScale;                  // 0x764, 0: no wind
    union {
        U32 flags;                  // 0x768, BridgeFlags
        struct {
            U32 moving : 1;
            U32 windy : 1;
            U32 loadOnCable0 : 1;     // the load is on the side of cable 0, which `side` points away from
            U32 unk_768 : 29;
        };
    };

    CSuspensionBridge();                                                // 0x800A1D18
    virtual const char* GetTypeName();                                  // slot 4, 0x800A5E54
    virtual ~CSuspensionBridge();                                       // slot 6, 0x800A1DE4
    virtual void PreUpdate();                                           // slot 14, 0x800A5484
    virtual void PostUpdate();                                           // slot 16, 0x800A5B50
    virtual void BeginStep();                               // slot 25, 0x800A5528
    virtual void Move(F32 dt);                               // slot 26, 0x800A55DC
    virtual void EndStep(F32 dt);                               // slot 27, 0x800A57CC
    virtual int Setup();                                           // slot 45, 0x800A1EB0
    virtual void PostSetup();                                          // slot 46, 0x800A29D0
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800A52F0
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800A53F4
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800A5B9C
};
SIZE_CHECK(CSuspensionBridge, 0x76C);
OFFSET_CHECK(CSuspensionBridge, cables, 0x448);
OFFSET_CHECK(CSuspensionBridge, modelInfo, 0x57C);
OFFSET_CHECK(CSuspensionBridge, userBone, 0x594);
OFFSET_CHECK(CSuspensionBridge, windScale, 0x764);

extern "C" {
extern S32 gBridgeCount;                        // number of suspension bridges, the last one frees the next table
extern GP(BridgeModelInfo) gBridgeModelInfo;        // one for each modelIndex
}

#endif
