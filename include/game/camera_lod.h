#ifndef GAME_CAMERA_LOD_H
#define GAME_CAMERA_LOD_H
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

class CCameraMgr;

// Interface of CameraLOD, without data. Descriptive name.
class CameraLODBase {
public:
    // vtable pointer at 0x0
    virtual int ComputeLevel(const Vec3f& p) = 0;                    // slot 0
    virtual float GetNearestCameraDistanceSq(const Vec3f* p) = 0;      // slot 1, squared
};

// Level of detail from the distance to the nearest camera. Name from a related engine.
class CameraLOD : public CameraLODBase {
public:
    S32 level;                            // 0x4, fixed level, -1: computed
    F32 LODScale;                         // 0x8, settings (original names)
    F32 ONCAMERA;                         // 0xC
    F32 NEARCAMERA;                       // 0x10
    F32 MEDIUMCAMERA;                     // 0x14
    F32 FARCAMERA;                        // 0x18
    F32 OFFCAMERA;                        // 0x1C
    F32 behind;                           // 0x20, level 5 for points less than this in front of the camera
    F32 squared[6];                       // 0x24, squares of the six values before
    S32 cameraCount;                      // 0x3C
    GP(CCameraMgr) cameras[4];            // 0x40

    CameraLOD();                          // 0x801CD438
    CameraLOD(CCameraMgr* camera, const char* name);    // not in the game: only its constants are left
    virtual int ComputeLevel(const Vec3f& p);                        // 0x801CD7DC
    virtual float GetNearestCameraDistanceSq(const Vec3f* p);          // 0x801CD85C
};
SIZE_CHECK(CameraLOD, 0x50);
OFFSET_CHECK(CameraLOD, squared, 0x24);

#endif
