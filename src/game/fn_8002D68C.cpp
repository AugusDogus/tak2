// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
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
#include "port/types.h"
#include "math/vec.h"
struct M33 {
    F32 m[9];
    void SetRotY(float a);
};
struct Model;
struct Creature;
struct Eye { char p0[0x64]; F32 dx, dy, dz; };
// Spline follower at +0x40c, vptr at +0xa0
struct Path {
    char p0[4]; S32 count; char p8[0xa0 - 8];
    int HasPoints() const { int r = 0; if (count != 0) r = 1; return r; }
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void SetSpeed(float v);         // +0x80
    virtual void SetMaxSpeed(float v);      // +0x88
};
struct Creature {
    char p0[0x1c]; S32 owner; char p20[0x34 - 0x20]; Vec3f pos; char p40[0x80 - 0x40]; GP(void) model;
    char p84[0x40c - 0x84]; Path path; S32 onPath; char p4b4[0x4dc - 0x4b4]; F32 speed;
    void FollowPath(Vec3f* pts, int n);
    void SetSpeed(float v);
};
struct Game { char pad[0x3dc]; GP(Creature) players[2]; U32 count; Creature* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern GP(Game) lbl_80404F64;
extern GP(Eye) lbl_8040572C;             // camera
extern F32 lbl_80406F68;                 // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
extern char lbl_803D5340[];              // message dispatcher
extern S32 lbl_80405F88;                 // random number state
extern S32 lbl_80405BEC;
void fn_801CA8D4(void*, int, void*, int);              // send a message with a payload
void fn_801CA81C(void*, int, int, void*, void*);
void fn_800B59C8(void*, Vec3f*);                      // aim point of an object
float fn_801CDFCC(S32*, float, float);                // random float in [a, b)
float fn_8018C24C(float, float);                      // atan2f
float fn_8018D424(float);                             // sinf
float fn_8018D25C(float);                             // cosf
Creature* fn_80099780(const char*, const char*, const char*, const char*, const Vec3f*, int, float);
void fn_80206BCC(void*, float);
void fn_80206BE4(void*, float, float, int);
void fn_802062E4(void*, Vec3f*, float, float);
void fn_80204A04(void*);
int fn_801C0BD0(const char*, void*, float, float, int);
void fn_801FF6BC(Path*, Vec3f*, int, int);            // build a spline path from points
void fn_802AB940(void*, int, const char*, void*);
void* memset(void*, int, unsigned int);
}
static inline Creature* Player(unsigned i) { return lbl_80404F64->Get(i); }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
inline void M33::SetRotY(float a) {
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    m[0] = c; m[1] = 0.0f; m[2] = -s;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = s; m[7] = 0.0f; m[8] = c;
}
static inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator/(const Vec3f& v, float s) { float k = 1.0f / s; return Vec3f(v.x * k, v.y * k, v.z * k); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline float Sq(float r) { return r * r; }
static inline float Half(float a) { return a * 0.5f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Rad(float d) { return lbl_80406F88 * d; }

inline void Creature::FollowPath(Vec3f* pts, int n) { fn_801FF6BC(&path, pts, n, 0); onPath = path.HasPoints(); }
inline void Creature::SetSpeed(float v) {
    speed = v;
    ((Path*)((char*)this + 0x40c))->SetMaxSpeed(v);
    ((Path*)((char*)this + 0x40c))->SetSpeed(v);
}

// Aim query message payload (position, view yaw, ranges, result object).
struct AimQuery {
    Vec3f pos;
    F32 yaw, zero, range, range2, range3, halfH, halfV;
    GP(char) result;
    S32 one;
};

// Throw an object at the best target in front of the camera (or a point ahead if none): spawns
// the projectile and gives it a 7-point spline path from a random side, ending beyond the target.
extern "C" void fn_8002D68C() {
    Creature* player = Player(0);
    AimQuery q;
    q.pos = player->pos;
    q.one = 1;
    q.result = 0;
    q.range = 30.0f;
    q.range2 = Sq(30.0f);
    q.range3 = Sq(30.0f);
    q.yaw = Atan2(-lbl_8040572C->dx, -lbl_8040572C->dz);
    q.zero = 0.0f;
    q.halfH = Half(Rad(80.0f));
    q.halfV = Half(Rad(50.0f));
    Vec3f P1;
    Vec3f O;
    Vec3f P2;
    fn_801CA8D4(lbl_803D5340, 0x2013e, &q, 0);
    char* target = q.result;
    if (target) {
        fn_800B59C8(target, &O);
    } else {
        float a = Atan2(-lbl_8040572C->dx, -lbl_8040572C->dz);
        M33 M;
        M.SetRotY(a);
        Vec3f fwd;
        Zero(fwd);
        SetZ(fwd, 1.0f);
        O = player->pos + fwd * M * 20.0f;
        O.y = Y(player->pos) + 4.0f;
    }
    Vec3f d = O - player->pos;
    Vec3f up;
    Zero(up);
    SetY(up, 1.0f);
    Vec3f dir;
    Zero(dir);
    SetZ(dir, 1.0f);
    float ang = fn_801CDFCC(&lbl_80405F88, 0.0f, lbl_80406F6C);
    M33 R;
    R.SetRotY(ang);
    dir = dir * R;
    if (target) {
        P1 = O + dir * 20.0f + up * 6.0f;
        P2 = O + -dir * 15.0f + up * 4.0f;
    } else {
        P1 = O + dir * 20.0f + up * 6.0f / 2.0f;
        P2 = O + -dir * 15.0f;
    }
    Creature* obj = fn_80099780("SpiritEagle", "SpiritEagle", "", "environ\\spiriteagle\\spiriteagle.adb", &P1, -1, 0.0f);
    fn_80206BCC(obj, 0.0f);
    fn_80206BE4(obj, 0.7f, 1.5f, 0);
    obj->owner = lbl_80405BEC;
    fn_802062E4(obj, &O, 0.0f, 0.0f);
    fn_80204A04(obj);
    fn_801C0BD0("eagle_screach", obj, 1.0f, 0.0f, 0);
    if (target) fn_801CA81C(lbl_803D5340, 0x2013d, 0, obj, target);
    Vec3f pts[7];
    memset(pts, 0, sizeof(pts));
    pts[0] = P1;
    pts[1] = dir * -5.0f + P1;
    pts[2] = dir * 10.0f + O;
    pts[3] = O + up * 0.2f;
    pts[4] = dir * -3.75f + O;
    pts[5] = dir * 7.5f + P2;
    pts[6] = P2;
    obj->FollowPath(pts, 7);
    obj->SetSpeed(20.0f);
    fn_802AB940(obj->model, 3, "pTarget", target);
}
