// ppcdiff: vfill=3 vstk=0   (virtual call returning Vec3f: the stub fills the return slot)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Throne;
struct Rot33 : Mtx33 {
    Rot33& operator=(const Rot33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
};
struct Path { char pad[0x14]; VS2(a) virtual Vec3f Tangent(float t); };   // vtable at +0x14
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern GP(char) lbl_80405780;            // name table
extern char lbl_803D5340[];              // message hub
extern char lbl_803D55F4[];              // parameter set
int fn_801E4564(Throne*);                // base init
int fn_80257444(char*, char*, int, int);     // in a2=1
int fn_8020F088(void*, Rot33*, Vec3f*, F32*, F32*, F32*, F32*, F32*, F32*);  // out a2=6 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
void fn_801CA53C(char*, char*, int);
void fn_8020B538(Throne*, float, float);
void fn_8020B34C(Throne*);
void fn_800F4164(Throne*);
int fn_8020D3A0(Rot33*, Vec3f*, int, int, int);  // out a1=9 in a2=3
char* fn_801E1E58(void*, const char*, const char*);  // lookup key
void* fn_8026C034(void);
Path* fn_8026C3A4(void*, const char*, int);
float fn_8026BB1C(Path*);                // path length
void fn_8023AF58(Throne*, float);
void fn_80205190(Throne* o, float f);
void fn_802052A4(Throne* o, float f);
void fn_802053BC(Throne* o, float f);
void fn_8020B5C8(Throne*, int);
float fn_8018C24C(float, float);         // atan2
}
struct Follow {
    S32 f0;
    GP(Path) path;           // +0x04
    char pad8[0x1c - 8];
    F32 t;                   // +0x1c
    int HasPath() const { int v = 0; if (path) v = 1; return v; }
    float T() const { return t; }
};
struct Inst { char pad[0xd8]; GP(void) mtx; };
struct Mount { GP(Inst) inst; };
struct Actor {
    char pad0[0x30];
    VS8(a) VS3(b) virtual void Slot11(int);   // vtable at +0x30
};
struct Throne : Actor {
    Vec3f pos;               // +0x34
    Rot33 rot;               // +0x40
    char pad64[0x194 - 0x64];
    char node[0x200 - 0x194];
    S32 nameId;              // +0x200
    char pad204[0x24c - 0x204];
    S32 f24c, f250;
    char pad254[0x40c - 0x254];
    Follow follow;           // +0x40c
    char pad42c[0x4b0 - 0x42c];
    S32 onPath;              // +0x4b0
    char pad4b4[0x534 - 0x4b4];
    F32 f534;
    char pad538[0x574 - 0x538];
    GP(Mount) mount;         // +0x574
    char pad578[0x5fc - 0x578];
    Vec3f localPos;          // +0x5fc
    Rot33 localRot;          // +0x608
    S32 f62c;
    Vec3f f630;
    char pad63c[0x648 - 0x63c];
    Vec3f start;             // +0x648
    S32 f654, f658, f65c, f660;
    char pad664[0x66c - 0x664];
    F32 yaw;                 // +0x66c
    F32 f670, f674, f678;
    char pad67c[0x688 - 0x67c];
    F32 f688, f68c;
    S32 f690;
    char pad694[0x69c - 0x694];
    GP(Path) path2;          // +0x69c
    F32 ratio;               // +0x6a0
    S32 f6a4;
    F32 f6a8;
    char pad6ac[0x6b8 - 0x6ac];
    F32 f6b8, f6bc, f6c0, f6c4, f6c8, f6cc, f6d0, f6d4, f6d8, f6dc;
    Rot33 restRot;           // +0x6e0
    S32 f704;
};
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Throne (path-following object, name "throne") initialisation after the base init: name id, yaw from its matrix, model bounds, message
// subscription, zeroed motion state (start position kept at +0x648), orientation from the path tangent at its start
// parameter (+0x428), optional second path from the parameter set (+0x69c; +0x6a0 = length ratio to the main path
// +0x410), default handling constants at +0x6b8.. and a copy of the start matrix at +0x6e0. Returns 0 when the base
// init fails.
extern "C" S32 fn_800F33A4(Throne* o)
{
    if (!fn_801E4564(o)) return 0;
    char name[] = "throne";
    o->nameId = fn_80257444(lbl_80405780, name, -1, sizeof(name));
    o->yaw = Atan2(o->rot.m[6], o->rot.m[8]);
    {
        PORT_TEMP0(F32, a);
        PORT_TEMP0(F32, b);
        PORT_TEMP0(F32, c);
        PORT_TEMP0(F32, d);
        PORT_TEMP0(F32, e);
        PORT_TEMP0(F32, f);
        fn_8020F088(o->mount->inst->mtx, &o->localRot, &o->localPos, &a, &b, &c, &d, &e, &f);
    }
    fn_801CA53C(lbl_803D5340, o->node, 0x20000);
    o->f654 = 0;
    o->f62c = 0;
    o->f670 = 0.0f;
    o->f658 = 0;
    o->f678 = 0.0f;
    Zero(o->f630);
    o->start = o->pos;
    o->f660 = 0;
    fn_8020B538(o, 0.75f, 0.75f);
    if (!o->f24c) {
        o->f250 = 1;
        fn_8020B34C(o);
    }
    int on = o->follow.HasPath();
    o->f534 = 0.0f;
    o->onPath = on;
    fn_800F4164(o);
    Vec3f tan = o->follow.path->Tangent(o->follow.T());
    fn_8020D3A0(&o->rot, &tan, 2, 1, 1);
    char* key = fn_801E1E58(lbl_803D55F4, "ai_parameter1_value", "ai_parameter1_value");
    if (key) o->path2 = fn_8026C3A4(fn_8026C034(), key, -1);
    if (o->path2) {
        o->ratio = fn_8026BB1C(o->path2) / fn_8026BB1C(o->follow.path);
    } else {
        fn_8023AF58(o, 0.0f);
        o->ratio = 1.0f;
    }
    fn_80205190(o, 0.5f);
    fn_802052A4(o, 0.5f);
    fn_802053BC(o, 0.5f);
    o->f6a4 = 0;
    o->f6a8 = 0.0f;
    o->f6b8 = 4.0f;
    o->f6bc = 0.3f;
    o->f6c0 = 0.3f;
    o->f6c4 = 1.0f;
    o->f6c8 = 0.6f;
    o->f6cc = 3.5f;
    o->f6d0 = 23.0f;
    o->f6d4 = 5.0f;
    o->f6d8 = 1.5f;
    o->f6dc = 0.0f;
    o->restRot = o->rot;
    o->f688 = 0.5f;
    o->f68c = 0.5f;
    o->f690 = 0;
    o->f704 = 0;
    o->Slot11(1);
    fn_8020B5C8(o, 1);
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0x92620000,a1+0x24c=0,a1+0x69c=0,a1+0x58=0x3f000000,a1+0x60=0x3f400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0x92620000,a1+0x24c=1,a1+0x69c=0x92630000,a1+0x58=0x3f000000,a1+0x60=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_8026C3A4=0x92650000 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0x92620000,a1+0x24c=1,a1+0x69c=0,a1+0x58=0xbf000000,a1+0x60=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_8026C3A4=0 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0,a1+0x24c=0,a1+0x69c=0x92630000,a1+0x58=0,a1+0x60=0
