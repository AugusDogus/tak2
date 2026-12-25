// ppcdiff-run: --sane PPC_VRET=0xf
// ppcdiff-run: --sane PPC_VRET=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_VRET=3 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0,0x920000f0=0x92300000,0x9230034c=0x92400000,0x92400004=0 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0,0x920000f0=0x92300000,0x9230034c=0x92400000,0x92400004=1 PPC_RET=fn_80214620=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Tuning { char pad[4]; S32 kayak; char pad8[0x30]; F32 lean, speed; char pad40[0x64]; F32 limit; };
struct Push : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Float {
    char pad[0x118];
    Push push;
    char pad124[0x34c - 0x124];
    GP(Tuning) tuning;
    int IsKayak() { int r = 1; if (tuning->kayak == 0) r = 0; return r; }
};
struct CamMode { char pad[0xc]; VS4(a) virtual S32 Id(); };
struct Pose {
    Vec3f pos;
    Mtx33 rot;
};
static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
extern "C" int fn_80214620(void*, int);             // camera mode switch
struct Cam {
    char pad[0x40];
    Pose cur;
    char modes[0x10];
    GP(CamMode) mode;
    S32 f84;
    F32 blend, t;
    char pad90[4];
    Pose from;
    int ModeId() { int id; if (!mode) id = 0; else id = mode->Id(); return id; }
    void Restart() { t = blend; from.pos = cur.pos; CopyMtx(from.rot, cur.rot); }
};
struct Player { char pad[0x5bc4]; GP(Cam) cam; };
struct Sound { char d[8]; };
struct FloatState {
    GP(Player) owner;
    GP(char) vt;
    char d8[0xe8];
    GP(Float) flt;
    Sound snd[3];
    char on[0x70];
    S32 leanMode;
    F32 lean;
    S32 speedMode;
    F32 speed;
    F32 limit;
    char d190[0x10];
    S32 camMode;
    void SetLean(int m, float v) { leanMode = m; lean = v; }
    void SetSpeed(int m, float v) { speedMode = m; speed = v; }
};
extern "C" {
void fn_8010F210(Player*, F32*, F32*);   // out a2=1 a3=1   stick
void fn_80167D8C(Float*, const char*, int, float);   // start an animation on the float
void fn_80168114(FloatState* a);
void fn_80169D38(FloatState* s, float sx, float sy);
void fn_8016AA94(Sound*, const char*, Player*);
void fn_80215158(Cam*, float);         // set blend time
}
// Start of the float-riding state (s; owner at +0, float at +0xf0): links the ride data, loads its three sounds,
// applies the current stick once, zeroes the float's push (+0x118) and takes the lean / speed limits from the
// float's config (+0x34c: +0x38, +0x3c, +0xa4), starts animation 0x4900 when the config asks for it, remembers
// the camera mode (+0x1a0) and, unless it is already 0xf, switches the camera to 0xf over 0.5 s.
extern "C" void fn_8016939C(FloatState* s)
{
    fn_80168114(s);
    fn_8016AA94(&s->snd[0], "JujuHoverEmitter", s->owner);
    fn_8016AA94(&s->snd[1], "JujuHoverEmitter2", s->owner);
    fn_8016AA94(&s->snd[2], "WakeEmitter", s->owner);
    PORT_TEMP0(F32, sx);
    PORT_TEMP0(F32, sy);
    fn_8010F210(s->owner, &sx, &sy);
    fn_80169D38(s, sx, sy);
    s->flt->push.Zero();
    s->SetLean(0, s->flt->tuning->lean);
    s->SetSpeed(0, s->flt->tuning->speed);
    s->limit = s->flt->tuning->limit;
    if (s->flt->IsKayak()) fn_80167D8C(s->flt, 0, 0x4900, 0.0f);
    Cam* cam = s->owner->cam;
    s->camMode = cam->ModeId();
    if (s->camMode != 0xf) {
        fn_80215158(cam, 0.5f);
        if (fn_80214620(cam->modes, 0xf)) cam->Restart();
    }
}
