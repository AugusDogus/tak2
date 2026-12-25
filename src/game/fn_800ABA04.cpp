#include "port/types.h"
#include "math/vec.h"
struct Mat33 {
    F32 m[9];
    Mat33& operator=(const Mat33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
extern "C" int fn_80214620(void*, int);             // camera mode switch
struct Camera {
    char p0[0x40];
    Vec3f pos;
    Mat33 rot;
    char modes[0x14];
    S32 hasSaved;
    F32 blend, now;
    char p90[4];
    Vec3f pos2;
    Mat33 rot2;
    // Switch mode; the current view is kept for blending.
    int SetMode(int mode)
    {
        if (!fn_80214620(modes, mode)) return 0;
        now = blend;
        pos2 = pos;
        rot2 = rot;
        return 1;
    }
};
struct Clock { char p0[0x1c]; F32 dt; };
struct Obj;
struct Trigger {
    char p0[0x250];
    S32 enabled;
    char p254[0x4f0 - 0x254];
    F32 delay;
    char p4f4[0x510 - 0x4f4];
    F32 shotTime;
    F32 timer;
    S32 savedMode;
    char p51c[0x528 - 0x51c];
    S32 hasShot;
    S32 occupied;
    S32 touched;
    char p534[4];
    U32 flags;
    char p53c[4];
    GP(GP(Obj)) users;                   // null-terminated
};
extern "C" {
extern Clock gTime;               // game clock
extern GP(Camera) gCameraMgr;          // camera manager
extern GP(char) gWorld;            // game globals
void fn_80066AC8(void*, int);
void fn_800AA50C(Trigger* t, int hit, int once);
void fn_800AAB4C(Trigger* t, int hit, int once);
void fn_800AB520(Trigger*);
void fn_800AB580(Trigger*, int);
void fn_800FC350(void*);
void fn_8020973C(Trigger* o);
char* CameraList_Find(void*, int);           // camera of a mode
void fn_80215158(void*, float);          // set blend time
void CActor_MarkForDeath(Trigger*, float);
}
// Per-frame tick of a trigger volume (s; sibling of the touch handler fn_800AB214). When its camera shot timer
// (s+0x514) runs out, the camera manager returns to the saved mode (s+0x518) with the view saved for blending, and
// a one-shot trigger (flag 2) removes itself. When its cooldown (s+0x4f0) runs out, fn_800AB520 fires and a
// trigger with a shot (s+0x528) starts the shot timer (s+0x510). Triggers with flag 0x40 then poll for their
// touchers (flags 0x80 / 0x100) and, once nothing is inside any more, release (fn_800AB580, s+0x52c cleared).
extern "C" void fn_800ABA04(Trigger* s)
{
    fn_8020973C(s);
    if (!s->enabled) return;
    if (!(s->timer <= 0.0f)) {
        s->timer -= gTime.dt;
        if (!(s->timer > 0.0f)) {
            s->timer = 0.0f;
            fn_80215158(gCameraMgr, 1.0f);
            if (s->savedMode == 0xa)
                fn_800FC350(CameraList_Find(gCameraMgr->modes, 0xa));
            gCameraMgr->SetMode(s->savedMode);
            fn_80066AC8(gWorld, 1);
            if (s->flags & 2)
                CActor_MarkForDeath(s, 0.0f);
        }
    }
    if (!(s->delay <= 0.0f)) {
        s->delay -= gTime.dt;
        if (!(s->delay > 0.0f)) {
            fn_800AB520(s);
            s->delay = 0.0f;
            if (s->hasShot)
                s->timer = s->shotTime;
        }
    }
    if (s->flags & 0x40) {
        if (!(s->flags & 0x20000)) {
            s->touched = 0;
            if (s->flags & 0x80)
                fn_800AA50C(s, s->occupied == 0, 1);
            if (!s->touched && (s->flags & 0x100))
                fn_800AAB4C(s, s->occupied == 0, 1);
            if (s->occupied && !s->touched) {
                fn_800AB580(s, 1);
                s->occupied = 0;
            }
        } else {
            if (s->flags & 0x80)
                fn_800AA50C(s, 1, 0);
            if (s->flags & 0x100)
                fn_800AAB4C(s, 1, 0);
            if (s->occupied && !s->users[0]) {
                fn_800AB580(s, 1);
                s->occupied = 0;
            }
        }
    }
}
