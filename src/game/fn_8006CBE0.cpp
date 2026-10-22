#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#include "game/widget.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* const lbl_80404F64;
extern char* const lbl_80404EDC;               // save data (+0x15c checkpoint record)
extern const S32 lbl_80404F00;
extern char* const lbl_8040572C;               // player cameras, 0xe0 bytes each
extern char lbl_80399440[];              // level table (0x34-byte entries from +0x20)
extern char lbl_80351DDC[];              // "last_fade"
void fn_80054B94(char*, Vec3f*, F32*);
int fn_80054FD4(char*, char*);
void fn_80111894(char*, float, Vec3f*);
int fn_80111714(char*);
void fn_80115A54(char*, float);
void fn_80111B00(char*);
void fn_800FC350(char*);
void fn_80104D2C(char*);
int fn_80214620(void*, int);             // camera mode switch
void fn_8011B9B8(char*, int, int, float);
void fn_80299610(int, int, int);
}
struct Ctl { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void Reset(int); };

static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
static inline void CamRestart(char* cam, float k) {
    F(float, cam, 0x8c) = k;
    if (F(int, cam, 0x84)) {
        F(float, cam, 0x8c) = F(float, cam, 0x88);
        F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
        CopyMtx(F(Mtx33, cam, 0xa0), F(Mtx33, cam, 0x4c));
    }
}
static inline void CamMode(int i, int mode) {
    char* cam = lbl_8040572C + i * 0xe0;
    if (fn_80214620(cam + 0x70, mode)) CamRestart(cam, 0.0f);
}
static inline unsigned LevelFlags(char* lv) { return F(unsigned, lbl_80399440 + 0x20, F(int, lv, 4) * 0x34); }
static inline int Hub(char* lv) {
    int r = 0;
    unsigned f = LevelFlags(lv);
    if (f & 0x20) r = 1;
    else if (f & 0x2000) r = 1;
    return r;
}
static inline int Music(char* lv) {
    int r = 0;
    unsigned f = LevelFlags(lv);
    if ((f & 0x10) || (F(int, lbl_80404EDC, 0xf0) && (f & 0x40))) r = 1;
    return r;
}

// Respawn player i: from a pending checkpoint (save +0x15c: restore position/yaw, clear it), or
// otherwise revive in place with at least 75% health (re-enabling the HUD after a death); reset
// the player's controllers, set the camera mode the level type wants, and (unless suppressed)
// restart the level fade/music (skipped for levels whose music keeps playing, unless a hub).
extern "C" void fn_8006CBE0(char* o, int i)
{
    int pending = 1;
    if (!F(int, lbl_80404EDC, 0x15c)) pending = 0;
    if (pending) {
        Vec3f* pos = (Vec3f*)(o + 0x54 + i * 0xc);
        fn_80054B94(lbl_80404EDC + 0x15c, pos, (F32*)(o + 0x6c + i * 4));
        F(int, lbl_80404EDC, 0x15c) = 0;
        fn_80111894(((GP(char)*)(o + 0x3dc))[i], ((F32*)(o + 0x6c))[i], pos);
        ((Ctl*)(o + 0x2718 + i * 0x198))->Reset(0);
        fn_800FC350(o + 0x2d18 + i * 0x260);
        fn_80104D2C(o + 0x3528 + i * 0x6c);
        char* cam = lbl_8040572C + i * 0xe0;
        if (fn_80214620(cam + 0x70, 10)) CamRestart(cam, 0.0f);
        return;
    }
    GP(char)* pl = (GP(char)*)(o + 0x3dc);
    if (!fn_80111714(pl[i])) fn_80111894(pl[i], ((F32*)(o + 0x6c))[i], (Vec3f*)(o + 0x54 + i * 0xc));
    char* p = pl[i];
    float hp = F(float, p, 0x21c);
    int dead = hp == 0.0f;
    float lo = F(float, p, 0x220) * 0.75f;
    fn_80115A54(p, hp <= lo ? lo : hp);
    if (dead && !(LevelFlags(F(char*, o, 0x3a0)) & 0x80))
        ((Widget*)F(char*, lbl_80404F64, 0x388c))->SetEnabled(0);
    char* fx = F(char*, pl[i], 0x5bf8);
    F(float, fx, 0x110) = F(float, fx, 0x108) = 1000.0f;
    fn_80111B00(pl[i]);
    ((Ctl*)(o + 0x2718 + i * 0x198))->Reset(0);
    fn_800FC350(o + 0x2d18 + i * 0x260);
    switch (F(int, F(char*, o, 0x3a0), 4)) {
    case 2: case 8: case 0x15: case 0x26: case 0x27:
        CamMode(i, 0xf);
        break;
    case 0x19: case 0x1a: case 0x1b:
        CamMode(i, 0xe);
        break;
    case 0x22:
        fn_8011B9B8(F(char*, pl[i], 0x5bf8), 0xb, 0, 1.0f);
        F(int, F(char*, pl[i], 0x5bf8), 0x208) = 0xb;
        CamMode(i, 10);
        break;
    case 0x1c:
        CamMode(i, 0x10);
        break;
    case 0xc: case 0x16: case 0x1e: case 0x1f: case 0x20:
        CamMode(i, 6);
        break;
    case 0xf: case 0x12: case 0x13:
        CamMode(i, 10);
        break;
    case 0x10:
    default:
        CamMode(i, 10);
        break;
    }
    if (lbl_80404F00) return;
    char* lv = F(char*, o, 0x3a0);
    int arg = 0;
    if (Hub(lv)) arg = ((S32*)(o + 0x3d0))[i];
    if (!Music(lv) || Hub(lv)) {
        if (F(int, lv, 4) == 7) fn_80299610(2, 0, arg);
        else fn_80299610(fn_80054FD4(lbl_80404EDC + 0x15c, lbl_80351DDC), 0, arg);
    }
}
// ppcdiff-sweep: poke=0x92600004 PPC_POKE=a1+0x3a0=0x92600000,0x80404EDC=0x92300000,0x9230015c=0,0x80404F00=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600004=7,0x80404EDC=0x92300000,0x9230015c=0,0x80404F00=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x9230015c=1 PPC_RET=fn_80214620=1 PPC_SEEDSTUB=1
