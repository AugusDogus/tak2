#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x10=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0,a1+0x188=0,a1+0x18c=0,a1+0x190=0,a1+0x194=0,a1+0x184=0x40400000
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
#include "math/vec.h"
#include "game/segquery.h"
#define SQF(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803D5278[];
extern GP(char) lbl_804055C4;
extern S32 lbl_80405BF4;
extern U32 lbl_80406FCC;
void fn_801012F8(char*);
void fn_80211888(char*, float);
void fn_80100F10(char*, float, float);
void fn_80211AAC(char*, char*);
void fn_80101C5C(char*);
void fn_8002E9AC(void*, int);
}
struct PadMgr { VS8(a) VS2(b) virtual char* State(int); };   // entry 10

// Camera follow update (p; second argument is passed through to fn_80211AAC): applies the pad's two axes to the
// angle (+0x14) and distance, runs the camera step, then casts a ray from the camera (+0x2c) toward the focus
// (+0x50) and re-seats it (fn_80101C5C) on a hit, or after the target has hardly moved for more than 2 s.
extern "C" void fn_8010137C(char* p, char* arg) {
    if (F(int, p, 0x15c) != 0) {
        fn_801012F8(p);
        F(int, p, 0x15c) = 0;
    }
    char* pad = ((PadMgr*)lbl_804055C4)->State(F(int, F(char*, p, 0x10), 0x60fc));
    float a = F(int, pad, 0xdc) != 0 ? F(float, pad, 0xa4) : 0.0f;
    float b = F(int, pad, 0xdc) != 0 ? F(float, pad, 0xa8) : 0.0f;
    float dt = lbl_803D5278[0];
    float x = b * dt;
    x = x + x;
    float na = F(float, p, 0x14) + x;
    F(float, p, 0x14) = na;
    fn_80211888(p, na + x);
    float zero = 0.0f;
    float k = dt * 10.0f;
    float turn = a * k;
    if (turn != zero) fn_80100F10(p, turn, 3.0f);
    fn_80211AAC(p, arg);
    RayQuery rq;
    char* Q = (char*)&rq;
    char* R = Q + 0x5c;
    SegQueryInitBase(&rq, zero, 1.0f);
    SQF(int, Q, 0x14) = lbl_80405BF4;
    Vec3f d = F(Vec3f, p, 0x2c) - F(Vec3f, p, 0x50);
    float l = d.Length();
    Vec3f n = d * (1.0f / l);
    d = n;
    Vec3f dir = d;
    SQF(Vec3f, R, 0x04) = F(Vec3f, p, 0x2c);
    SQF(Vec3f, R, 0x10) = dir;
    SQF(unsigned, R, 0x1c) = RqIns(SQF(unsigned, R, 0x1c), lbl_80406FCC, lbl_80406FD8);
    SegPoolReset();
    char* hit = SegQueryCast(&rq);
    if (hit) fn_80101C5C(p);
    Vec3f pos2 = F(Vec3f, F(char*, p, 0x10), 0x34);
    Vec3f dd = F(Vec3f, p, 0x188) - pos2;
    float dist = dd.Length();
    float tm;
    if (dist < 0.001f) {
        if (F(int, p, 0x194) == 0) {
            if (F(float, p, 0x184) > 2.0f) fn_80101C5C(p);
        }
        tm = F(float, p, 0x184) + lbl_803D5278[0];
    } else {
        tm = zero;
        F(int, p, 0x194) = 0;
    }
    F(float, p, 0x184) = tm;
    F(Vec3f, p, 0x188) = pos2;
    fn_8002E9AC(&rq, 2);
}
