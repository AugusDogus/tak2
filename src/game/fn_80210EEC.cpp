#include "port/types.h"
#include "math/vec.h"
inline void* operator new(unsigned, void* p) { return p; }
extern "C" {
extern char lbl_8037F5A8[];
extern F32 lbl_80405710, lbl_80405714;   // wanted radius and height
}
struct Vert : Vec3f { Vert() {} };
struct CamBase {
    S32 a, b, c;
    GP(char) vt;
    CamBase() { a = 0; b = 0; c = 0; vt = lbl_8037F5A8; }
};
struct OrbitCam : CamBase {
    S32 target;                         // 0x10
    F32 height;                         // 0x14, above the target
    F32 radius;                         // 0x18
    F32 spin;                           // 0x1c, angular speed
    F32 decay;                          // 0x20
    F32 f24;
    F32 follow;                         // 0x28, share of the target's movement
    Vec3f eye;                          // 0x2c
    char p38[0x44 - 0x38];
    Vec3f lastFocus;                    // 0x44
    char p50[0x5c - 0x50];
    S32 resets;                         // 0x5c
    char p60[0x78 - 0x60];
    S32 fixed, f7c;                     // 0x78
    F32 easeLeft;                       // 0x80
    char p84[0x9c - 0x84];
    Vert feelers[12];                   // 0x9c
    OrbitCam() {}
    void Init(float sp, float de, float k24, float fo)
    {
        target = 0;
        height = lbl_80405714;
        radius = lbl_80405710;
        spin = sp;
        decay = de;
        f24 = k24;
        follow = fo;
        resets = 0;
        easeLeft = 0.0f;
        fixed = 0;
        f7c = 0;
        eye.Set(0.0f, 0.0f, -radius);
        lastFocus.Set(0.0f, 0.0f, 0.0f);
    }
};
// Constructor of the orbit camera.
extern "C" OrbitCam* fn_80210EEC(OrbitCam* o)
{
    new (o) OrbitCam;
    o->Init(0.0f, 1.0f, 2.0f, 0.5f);
    return o;
}
