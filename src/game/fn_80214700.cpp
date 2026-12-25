#include "port/types.h"
#include "math/vec.h"
inline void* operator new(unsigned, void* p) { return p; }
extern "C" {
extern char lbl_80345390[];   // vtable of Camera
extern char lbl_8037F5E8[];   // vtable of CameraStack
}
struct Camera {
    S32 prev, next, id;
    GP(char) vt;
    Camera() { vt = lbl_80345390; prev = 0; next = 0; id = 0; }
};
// List head of the active cameras, itself a camera.
struct CameraStack : Camera {
    GP(Camera) cur;
    CameraStack() { vt = lbl_8037F5E8; cur = 0; }
};
struct M4 {
    F32 m[16];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct M3 {
    F32 m[9];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct CameraMgr {
    M4 world;
    Vec3f pos;
    M3 rot;
    CameraStack stack;
    S32 blending;
    F32 blendTime, blendLeft;
    S32 hold;
    Vec3f fromPos;
    M3 fromRot;
    F32 shake[4];
    S32 shakeOn, pd8, pdc;
};
extern "C" void fn_802152D8(CameraMgr*);   // clears the shake
// Constructor of the camera manager: empty stack, no blend, identity matrices.
extern "C" CameraMgr* CCameraMgr_ctor(CameraMgr* o)
{
    new (&o->stack) CameraStack;
    o->blending = 0;
    o->blendTime = 2.0f;
    o->blendLeft = 0.0f;
    o->hold = 0;
    o->pdc = 0;
    fn_802152D8(o);
    o->shakeOn = 1;
    o->world.SetIdentity();
    Zero(o->pos);
    o->rot.SetIdentity();
    return o;
}
