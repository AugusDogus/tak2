#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
// ppcdiff_c: retmod=fn_8013D230:14 zeroish=fn_801152A8,fn_8011515C,fn_801386D8 frange=8
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F70;   // pi / 2
extern char lbl_80360E80[];  // "thwarkChargeEmitterHandle"
extern char lbl_803D5340[];  // message dispatcher
int fn_8013D230(char*);
void fn_8015C4DC(char*);
void fn_80130734(char*);
int fn_801152A8(char*);
void fn_80115318(char*, int);
int fn_8011515C(char*, const char*, int);
void fn_80287308(unsigned h);   // the handle fn_8011515C returned (PORT proto_asm 2026-10-06)
void fn_801150F4(char*, const char*, int, int);
void fn_801380EC(char*);
int fn_801CA8D4(char*, int, int, char*);
void fn_80115880(char*, float);
float fn_8018C24C(float, float);
void fn_80118E08(char*);
void fn_80130B38(char*);
int fn_801386D8(char*);
void fn_801187FC(char*, int, int, int, int, int);
}
struct Ctl { char pad[0x4]; VS8(a) VS8(b) VS8(c) virtual int s24(); };
static inline Vec3f Neg(const Vec3f& d) { return Vec3f(-d.x, -d.y, -d.z); }
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Yaw(const Vec3f& v) { float x = v.x, z = v.z; if (z == 0.0f) { if (x == 0.0f) return 0.0f; if (x > 0.0f) return lbl_80406F68 * 0.5f; return -lbl_80406F68 * 0.5f; } return fn_8018C24C(x, z); }
#define G F(char*, p, 0)

struct Pl { char p0[0x64]; Vec3f vel; char p70[0x224 - 0x70]; F32 f224; };
struct Own { GP(Pl) pl; };
// Move the player by stick input `dir` scaled by `a`, turning to face the motion (mode = move kind).
extern "C" void fn_80138210(char* p, int unused, Vec3f* dir, float a, float b, int mode) {
    if (F(Ctl*, p, 0x638)->s24() != 0) return;
    if (fn_8013D230(p) == 1) return;
    if (fn_8013D230(p) == 2) fn_8015C4DC(p + 0xac8);
    if (fn_8013D230(p) == 0xd) {
        if (F(int, p, 0x2108) > 1) return;
        fn_80130734(p);
    }
    if (fn_801152A8(G) != 0) fn_80115318(G, 0);
    if (unsigned h = fn_8011515C(G, lbl_80360E80, 0)) {
        fn_80287308(h);
        fn_801150F4(G, lbl_80360E80, 0, 0);
    }
    if (F(int, G, 0x210) > 2) return;
    if (F(short, F(char*, F(char*, G, 0x80), 0xf0), 0xa) == 0x3700) return;
    if (mode == 0x35) {
        fn_801380EC(p);
        return;
    }
    b = -b;
    if (mode == 0x66) fn_801CA8D4(lbl_803D5340, 0x200db, (int)b, p);
    fn_80115880(G, b);
    F(float, G, 0x224) = 0.5f;
    Vec3f v = Neg(*dir);
    v *= a;
    Vec3f& r = v;
    if (F(int, p, 0x2824) != 0) {
        if (mode == 0x1c || mode == 0x37) r.y = 0.0f;
        else r.y = Max(r.y, a * 0.3f);
    }
    int turned = 0;
    if (a > 5.0f) {
        ((Own*)p)->pl->vel += v;
        float ang = Yaw(v);
        float d = F(float, G, 0x36c) - ang;
        if (d > 1000.0f || !(d >= -1000.0f)) d = 0.0f;
        while (d < -lbl_80406F68) d += lbl_80406F6C;
        while (d > lbl_80406F68) d -= lbl_80406F6C;
        if (fabsf(d) > lbl_80406F70) {
            ang = ang + lbl_80406F68;
            if (ang > 1000.0f || !(ang >= -1000.0f)) ang = 0.0f;
        while (ang < -lbl_80406F68) ang += lbl_80406F6C;
        while (ang > lbl_80406F68) ang -= lbl_80406F6C;
            turned = 1;
        }
        F(float, G, 0x36c) = ang;
    }
    fn_80118E08(G);
    if (a > 5.0f) {
        if (fn_8013D230(p) != 6) {
            fn_80130B38(p);
            F(int, p, 0x2960) = 1;
            F(int, p, 0x2964) = turned ^ 1;
        }
    } else {
        if (fn_8013D230(p) == 6) fn_80130734(p);
        if (fn_801386D8(p) == 0) fn_801187FC(G, 0x1400, 0, 0, 0, 1);
    }
}
