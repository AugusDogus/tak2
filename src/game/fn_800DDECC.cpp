// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x24c=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x58=0,a1+0x60=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x58=0x3f800000,a1+0x60=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x58=0xbf800000,a1+0x60=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=0
#include "port/types.h"
#include "math/vec.h"
struct Cannon {
    char p0[0x34];
    Vec3f pos;            // 0x34
    Mtx33 rot;            // 0x40
    char p64[0x194 - 0x64];
    char listener[0x200 - 0x194];
    S32 resId;            // 0x200
    char p204[0x24c - 0x204];
    S32 noRest;           // 0x24c
    S32 atRest;           // 0x250
    char p254[0x4b0 - 0x254];
    S32 f4b0;
    char p4b4[0x534 - 0x4b4];
    F32 f534;
    char p538[0x7c8 - 0x538];
    S32 f7c8;
    char p7cc[0x82c - 0x7cc];
    S32 f82c;
    Vec3f f830;
    char p83c[0x848 - 0x83c];
    Vec3f home;           // 0x848
    Vec3f ang;            // 0x854
    S32 f860, f864, f868, f86c, f870;
    char p874[0x880 - 0x874];
    F32 f880;
    S32 f884;
    F32 f888;
    S32 f88c, f890;
    char p894[0x8a0 - 0x894];
    F32 f8a0;
    S32 f8a4, f8a8, f8ac, f8b0, f8b4;
    F32 f8b8;
    char p8bc[8];
    S32 f8c4[3];
};
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern char* lbl_80405780;
extern char lbl_803D5340[];              // message hub
int fn_80092DFC(Cannon* o);              // base init
int fn_800DF054(Cannon*);
float fn_8018C24C(float, float);         // atan2
void fn_801CA53C(char*, char*, int);      // listen for messages
void fn_8020B34C(Cannon*);
void fn_8020B538(Cannon*, float, float);
int fn_80257444(char*, const char*, int, int);
}
static inline float Atan2(float x, float z)
{
    float r;
    if (z == 0.0f) {
        if (x == 0.0f) r = 0.0f;
        else if (!(x <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = fn_8018C24C(x, z);
    return r;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetX(Vec3f& v, float x) { v.x = x; }
static inline void SetY(Vec3f& v, float x) { v.y = x; }
static inline void SetZ(Vec3f& v, float x) { v.z = x; }
static inline float Y(const Vec3f& v) { return v.y; }
// Init of a creature (s) after the base init (0 if that fails): a resource id (+0x200) is looked up by name, the
// heading (+0x858, copied to +0x8a0) taken from the forward axis (+0x58, +0x60), the brain state cleared, the
// start position remembered (+0x848), the listener +0x194 registered for class 0x20000, the body scale set to
// 0.75 and, unless +0x24c, the creature put to rest (+0x250 = 1); then fn_800DF054 and the last counters. Returns 1.
extern "C" int fn_800DDECC(Cannon* s)
{
    if (!fn_80092DFC(s)) return 0;
    char name[] = "throne";
    s->resId = fn_80257444(lbl_80405780, name, -1, 7);
    SetZ(s->ang, 0.0f);
    SetY(s->ang, Atan2(s->rot.m[6], s->rot.m[8]));
    s->ang.x = 0.0f;
    s->f8a0 = Y(s->ang);
    s->f870 = 0;
    s->f88c = 0;
    s->f8ac = 0;
    fn_801CA53C(lbl_803D5340, s->listener, 0x20000);
    s->f860 = 0;
    s->f890 = 0;
    s->f82c = 0;
    s->f880 = 0.0f;
    s->f864 = 0;
    s->f888 = 0.0f;
    Zero(s->f830);
    s->home = s->pos;
    s->f8b4 = -1;
    s->f86c = 0;
    s->f7c8 = 0;
    for (int k = 0; k < 3; k++) s->f8c4[k] = 0;
    fn_8020B538(s, 0.75f, 0.75f);
    if (s->noRest == 0) {
        s->atRest = 1;
        fn_8020B34C(s);
    }
    s->f4b0 = 0;
    s->f534 = 0.0f;
    fn_800DF054(s);
    s->f8a8 = 0;
    s->f8b0 = 0;
    s->f8b8 = 0.0f;
    return 1;
}
