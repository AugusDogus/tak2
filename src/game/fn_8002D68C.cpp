// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;                 // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) lbl_8040572C;                 // camera
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
extern char lbl_803D5340[];                // message dispatcher
extern char lbl_80405F88[];                // random number state
extern S32 lbl_80405BEC;
extern char lbl_80347470[], lbl_8034747C[], lbl_80347480[], lbl_803474A4[], lbl_803474B4[];
int fn_801CA8D4(char*, int, void*, int);   // send a message with a payload
void fn_801CA81C(char*, int, int, int, char*);
void fn_800B59C8(char*, Vec3f*);           // aim point of an object; out a2=3
float fn_801CDFCC(char*, float, float);    // random float in [a, b)
float fn_8018C24C(float, float);           // atan2f
float fn_8018D424(float);                  // sinf
float fn_8018D25C(float);                  // cosf
char* fn_80099780(char*, char*, char*, char*, char*, int, float);   // create an object by names; in a5=3
void fn_80206BCC(char*, float);
void fn_80206BE4(char*, float, float, int);
void fn_802062E4(char*, Vec3f*, float, float);   // in a2=3
void fn_80204A04(char*);
void fn_801C0BD0(char*, char*, int, float, float);
void fn_801FF6BC(void*, void*, int, int);  // build a spline path from points; in a2=21
void fn_802AB940(void*, int, char*, char*);
void* memset(void*, int, ...);   // out a1=21
}

struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) { return ((PGlobals*)lbl_80404F64)->Get(i); }

// Path component at obj+0x40c, vptr at +0xa0: vtable entries +0x80 and +0x88 take a speed.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Aim query message payload (position, view yaw, ranges, result object).
struct AimQuery {
    Vec3f pos;
    F32 yaw, zero, range, range2, range3, halfH, halfV;
    GP(char) result;
    S32 one;
};

// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0x92300000 PPC_POKE=0x8040572C=0x92400000,0x92400064=0x3f800000,0x9240006c=0x3f000000
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0x92300000 PPC_POKE=0x8040572C=0x92400000,0x92400064=0x3f800000,0x9240006c=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0x92300000 PPC_POKE=0x8040572C=0x92400000,0x92400064=0xbf800000,0x9240006c=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0x92300000 PPC_POKE=0x8040572C=0x92400000,0x92400064=0,0x9240006c=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0 PPC_POKE=0x8040572C=0x92400000,0x92400064=0x3f800000,0x9240006c=0x3f000000
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0 PPC_POKE=0x8040572C=0x92400000,0x92400064=0x3f800000,0x9240006c=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0 PPC_POKE=0x8040572C=0x92400000,0x92400064=0xbf800000,0x9240006c=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0 PPC_POKE=0x8040572C=0x92400000,0x92400064=0,0x9240006c=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0x92300000;fn_801FF6BC:a1+4=0
// ppcdiff-run: PPC_AFTER=fn_801CA8D4:a3+0x28=0x92300000;fn_801FF6BC:a1+4=1
// Throw an object at the best target in front of the camera (or a point ahead if none): spawns
// the projectile and gives it a 7-point spline path from a random side, ending beyond the target.
extern "C" void fn_8002D68C() {
    char* player = Player(0);
    PORT_TEMP0(AimQuery, q);
    q.pos = F(Vec3f, player, 0x34);
    q.one = 1;
    q.result = 0;
    q.range2 = 30.0f * 30.0f;
    q.range = 30.0f;
    q.range3 = 30.0f * 30.0f;
    q.yaw = Atan2(-F(F32, lbl_8040572C, 0x64), -F(F32, lbl_8040572C, 0x6c));
    q.zero = 0.0f;
    q.halfH = lbl_80406F88 * 80.0f * 0.5f;
    q.halfV = lbl_80406F88 * 50.0f * 0.5f;
    fn_801CA8D4(lbl_803D5340, 0x2013e, &q, 0);
    char* target = q.result;
    PORT_TEMP0(Vec3f, O);
    if (target) {
        fn_800B59C8(target, &O);
    } else {
        float a = Atan2(-F(F32, lbl_8040572C, 0x64), -F(F32, lbl_8040572C, 0x6c));
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        Vec3f dir = Vec3f(s, 0.0f, c);
        Vec3f off = dir * 20.0f;
        O = Vec3f(F(F32, player, 0x34) + off.x, F(F32, player, 0x38) + off.y, F(F32, player, 0x3c) + off.z);
        O.y = F(F32, player, 0x38) + 4.0f;
    }
    Vec3f d = O - F(Vec3f, player, 0x34);
    Vec3f up = Vec3f(0.0f, 1.0f, 0.0f);
    float ang = fn_801CDFCC(lbl_80405F88, 0.0f, lbl_80406F6C);
    float sn = fn_8018D424(ang), cs = fn_8018D25C(ang);
    Vec3f fwd = Vec3f(sn, 0.0f, cs);          // random horizontal direction
    PORT_TEMP0(Vec3f, P1);
    Vec3f P2;
    if (target) {
        P1 = O + fwd * 20.0f + up * 6.0f;
        P2 = O + fwd * -15.0f + up * 4.0f;
    } else {
        P1 = O + fwd * 20.0f + up * (6.0f / 2.0f);
        P2 = O + fwd * -15.0f;
    }
    char* obj = fn_80099780(lbl_80347470, lbl_80347470, lbl_8034747C, lbl_80347480, (char*)&P1, -1, 0.0f);
    fn_80206BCC(obj, 0.0f);
    fn_80206BE4(obj, 0.7f, 1.5f, 0);
    F(S32, obj, 0x1c) = lbl_80405BEC;
    fn_802062E4(obj, &O, 0.0f, 0.0f);
    fn_80204A04(obj);
    fn_801C0BD0(lbl_803474A4, obj, 0, 1.0f, 0.0f);
    if (target) fn_801CA81C(lbl_803D5340, 0x2013d, 0, (int)obj, target);
    PORT_TEMP0(Vec3f, pts[7]);
    memset(pts, 0, 0x54);
    pts[0] = P1;
    pts[1] = P1 + fwd * -5.0f;
    pts[2] = O + fwd * 10.0f;
    pts[3] = O + up * 0.2f;
    pts[4] = O + fwd * -3.75f;
    pts[5] = P2 + fwd * 7.5f;
    pts[6] = P2;
    char* path = obj + 0x40c;
    fn_801FF6BC(path, pts, 7, 0);
    F(S32, obj, 0x4b0) = F(S32, path, 4) != 0;
    float k = 20.0f;
    F(F32, obj, 0x4dc) = k;
    VFN(void, (char*, float), path, 0xa0, 0x88)(VTHIS(path, 0xa0, 0x88), k);
    VFN(void, (char*, float), path, 0xa0, 0x80)(VTHIS(path, 0xa0, 0x80), k);
    fn_802AB940(F(GP(void), obj, 0x80), 3, lbl_803474B4, target);
}
