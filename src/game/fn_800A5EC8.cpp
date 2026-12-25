// ppcdiff-run: PPC_RET=fn_801E2198=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=1,fn_801E1E04=0 PPC_RETF=fn_801E1E30=15.0 PPC_POKE=a1+0x2a4=0x3f000000,a1+0x34=0x40000000,a1+0x3c=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=1,fn_801E1E04=1 PPC_RETF=fn_801E1E30=3.38999991291338e+38 PPC_POKE=a1+0x2a4=0xbf800000,a1+0x34=0x40000000,a1+0x3c=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E2198=1 PPC_POKE=a1+0x2a4=0x40000000,a1+0x34=0x41200000,a1+0x3c=0x40400000
#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 id, mask; };
struct Rider { U32 type; char p4[0x34 - 4]; Vec3f pos; };
struct Teeter {
    char p0[0x34];
    Vec3f pos;
    char p40[0x70 - 0x40];
    Vec3f vel;           // 0x70
    char p7c[0x250 - 0x7c];
    S32 active;
    char p254[0x2a4 - 0x254];
    F32 heading;
    char p2a8[0x4ec - 0x2a8];
    S32 seesaw;          // 0x4ec: tilts about one axis only
    F32 f4f0;
    F32 mass;            // 0x4f4
    F32 minX, maxX, minZ, maxZ;     // 0x4f8
    F32 initX;           // 0x508
    F32 maxSpeed;        // 0x50c
    F32 lastHeading;     // 0x510
    Vec3f normal;        // 0x514
    F32 offset;
    GP(Rider) riders[5]; // 0x524
    S32 count;           // 0x538
    F32 torque;          // 0x53c
    Vec3f lastVel;       // 0x540
    U32 startTime;       // 0x54c
    S32 f550;
    Vec3f push;          // 0x554
    S32 f560;
};
extern "C" {
extern F32 lbl_80406F88;           // degrees to radians
extern char lbl_803D55F4[];              // parameter set
int fn_801E2198(Teeter*);                // base init
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);     // select section
int fn_801E1E04(char*, const char*, const char*);     // int parameter
float fn_801E1E30(char*, const char*, const char*);   // float parameter (3.39e38 when missing)
void fn_80205600(Teeter*, float);         // set x rotation
void fn_80205704(Teeter*, float);         // set z rotation
int fn_80204F30(Teeter*);
unsigned fn_801BC6C4(void);              // milliseconds
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
#define READ_ANGLE(key, old, member) v = fn_801E1E30(lbl_803D55F4, key, old); if (v != 3.39e38f) member = v * lbl_80406F88;
// Teeter board (seesaw) initialisation: default limits of +-20 degrees on both axes, mass 10, maximum rotation speed
// 10000, the board's facing plane from its heading and position, then the "teeter_info" parameters override them
// (angles in degrees), the start time and a cleared push accumulator.
extern "C" int fn_800A5EC8(Teeter* o)
{
    if (!fn_801E2198(o))
        return 0;
    o->seesaw = 1;
    o->f4f0 = 0.5f;
    o->mass = 10.0f;
    o->minX = -(lbl_80406F88 * 20.0f);
    o->maxX = lbl_80406F88 * 20.0f;
    o->minZ = -(lbl_80406F88 * 20.0f);
    o->maxZ = lbl_80406F88 * 20.0f;
    o->maxSpeed = 10000.0f;
    o->lastHeading = o->heading;
    o->normal.Set(-fn_8018D424(o->lastHeading), 0.0f, -fn_8018D25C(o->lastHeading));
    o->offset = -Dot(o->normal, o->pos);
    o->count = 0;
    o->torque = 0.0f;
    o->lastVel.y = 0.0f;
    o->f560 = 0;
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, "teeter_info");
    float v;
    v = fn_801E1E30(lbl_803D55F4, "teeter_init_x_rotation", "init_xangle");
    if (v != 3.39e38f) {
        o->initX = v * lbl_80406F88;
        fn_80205600(o, o->initX);
    }
    READ_ANGLE("teeter_min_x_rotation", "min_xangle", o->minX)
    READ_ANGLE("teeter_max_x_rotation", "max_xangle", o->maxX)
    v = fn_801E1E30(lbl_803D55F4, "teeter_init_z_rotation", "init_zangle");
    if (v != 3.39e38f)
        fn_80205704(o, v * lbl_80406F88);
    READ_ANGLE("teeter_min_z_rotation", "min_zangle", o->minZ)
    READ_ANGLE("teeter_max_z_rotation", "max_zangle", o->maxZ)
    READ_ANGLE("teeter_max_rotation_speed", "max_rotation_speed", o->maxSpeed)
    v = fn_801E1E30(lbl_803D55F4, "teeter_mass", "mass");
    if (v != 3.39e38f)
        o->mass = v;
    {
        int v = fn_801E1E04(lbl_803D55F4, "teeter_seesaw", "seesaw");
        if (v != 3.39e38f)
            o->seesaw = v ? 1 : 0;
    }
    fn_80204F30(o);
    o->startTime = fn_801BC6C4();
    Zero(o->push);
    o->f550 = 0;
    return 1;
}
