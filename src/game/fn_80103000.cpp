#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rot {
    F32 m[9];
    Rot& operator=(const Rot& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Mode { char pad[0xc]; VS4(a) virtual int Id(); };
struct ModeA { char pad[0x30]; Vec3f ofs, look; };
struct Modes {
    char pad[0x10];
    GP(Mode) cur;
    int Id() { int id; if (cur == 0) id = 0; else id = cur->Id(); return id; }
};
extern "C" {
extern const F32 lbl_80406F68;                 // pi
int fn_80103938(void*);
int fn_801039E4(void*);
int fn_80104A14(void*);
float atan2f(float, float);         // atan2
int fn_80214620(Modes*, int);            // camera mode switch
ModeA* CameraList_Find(Modes*, int);         // camera mode object by id
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
struct Cam {
    char pad[0x40];
    Vec3f pos; Rot rot;            // 0x40, 0x4c
    Modes modes;                   // 0x70
    S32 blend; F32 time, left;     // 0x84
    char p90[4];
    Vec3f fromPos; Rot fromRot;    // 0x94, 0xa0
    void SetMode(int id) {
        if (fn_80214620(&modes, id)) {
            left = 0.0f;
            if (blend) {
                left = time;
                fromPos = pos;
                fromRot = rot;
            }
        }
    }
};
struct Player { char pad[0x5bc4]; GP(Cam) cam; };
struct Ovr {
    char pad[0x10]; GP(Player) player; char p14[4]; S32 mode, back; Vec3f look, ofs; F32 yaw;
    char p3c[0x20]; F32 dist; char p60[0x50]; S32 fb0;
};
struct Seg { Vec3f a, b; Seg() {} };   // line segment
// Starts a scripted camera (kind 4, 6 or 7) for the player: unless the scripted mode 0xd is already on,
// the mode being replaced is remembered and, when it is the chase camera (0xa), its eye and target, the
// heading from the target back to the eye and the flat distance. After the kind's own setup the camera
// switches to mode 0xd, saving the current view for blending when a blend is running.
extern "C" void fn_80103000(Ovr* s, int kind)
{
    Cam* cam = s->player->cam;
    if (cam->modes.Id() != 0xd) {
        int old = cam->modes.Id();
        s->back = old;
        s->mode = kind;
        s->fb0 = 0;
        if (old == 0xa) {
            ModeA* m = CameraList_Find(&cam->modes, 0xa);
            s->look = m->look;
            s->ofs = m->ofs;
            Seg line;
            Vec3f d = s->ofs - s->look;
            s->yaw = Atan2(d.x, d.z) + lbl_80406F68;
            s->dist = sqrtf(d.x * d.x + d.z * d.z);
        }
    } else {
        s->fb0 = 0;
    }
    if (kind == 4) fn_80103938(s);
    else if (kind == 6) fn_801039E4(s);
    else if (kind == 7) fn_80104A14(s);
    cam->SetMode(0xd);
}
