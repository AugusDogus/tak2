// ppcdiff: vfill=3 vstk=0   (virtual call returning Vec3f: the stub fills the return slot)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern GP(char) lbl_80405780;            // name table
extern char lbl_803D5340[];              // message hub
extern char lbl_803D55F4[];              // parameter set
extern char lbl_8035A428[];              // "throne"
extern char lbl_8035EB54[];              // "ai_parameter1_value"
int fn_801E4564(char*);                  // base init
int fn_80257444(char*, char*, int, int);     // in a2=1
void fn_8020F088(void*, float*, float*, float*, float*, float*, float*, float*, float*);  // out a2=6 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
void fn_801CA53C(char*, char*, int);
void fn_8020B538(char*, float, float);
void fn_8020B34C(char*);
void fn_800F4164(char*);
void fn_8020D3A0(float*, Vec3f*, int, int, int);  // out a1=9 in a2=3
char* fn_801E1E58(void*, const char*, const char*);  // lookup key
void* fn_8026C034(void);
void* fn_8026C3A4(void*, const char*, int);
float fn_8026BB1C(void*);                // path length
void fn_8023AF58(void*, float);
void fn_80205190(void* o, float f);
void fn_802052A4(void* o, float f);
void fn_802053BC(void* o, float f);
void fn_8020B5C8(void*, int);
float fn_8018C24C(float, float);         // atan2
}
struct Path { char pad[0x14]; VS2(a) virtual Vec3f Tangent(float t); };   // +0x18
struct Actor30 { char pad[0x30]; VS8(a) VS3(b) virtual void Slot11(int); };
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f)
            return 0.0f;
        if (OLe(x, 0.0f))
            return -lbl_80406F68 * 0.5f;
        return lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// Throne (path-following object, name "throne") initialisation after the base init: name id, yaw from its matrix, model bounds, message
// subscription, zeroed motion state (start position kept at +0x648), orientation from the path tangent at its start
// parameter (+0x428), optional second path from the parameter set (+0x69c; +0x6a0 = length ratio to the main path
// +0x410), default handling constants at +0x6b8.. and a copy of the start matrix at +0x6e0. Returns 0 when the base
// init fails.
extern "C" S32 fn_800F33A4(char* o)
{
    if (!fn_801E4564(o))
        return 0;
    PORT_TEMP0(char, name[8]);
    for (int i = 0; i < 7; i++)
        name[i] = lbl_8035A428[i];
    F(S32, o, 0x200) = fn_80257444(lbl_80405780, name, -1, 7);
    F(F32, o, 0x66c) = Atan2(F(F32, o, 0x58), F(F32, o, 0x60));
    {
        PORT_TEMP0(F32, a);
        PORT_TEMP0(F32, b);
        PORT_TEMP0(F32, c);
        PORT_TEMP0(F32, d);
        PORT_TEMP0(F32, e);
        PORT_TEMP0(F32, f);
        fn_8020F088(F(GP(void), F(GP(char), F(GP(char), o, 0x574), 0), 0xd8), &F(F32, o, 0x608), &F(F32, o, 0x5fc), &a, &b, &c, &d, &e, &f);
    }
    fn_801CA53C(lbl_803D5340, o + 0x194, 0x20000);
    F(S32, o, 0x654) = 0;
    F(S32, o, 0x62c) = 0;
    F(F32, o, 0x670) = 0.0f;
    F(S32, o, 0x658) = 0;
    F(F32, o, 0x678) = 0.0f;
    F(F32, o, 0x630) = 0.0f;
    F(F32, o, 0x638) = 0.0f;
    F(F32, o, 0x634) = 0.0f;
    F(U32, o, 0x648) = F(U32, o, 0x34);
    F(U32, o, 0x64c) = F(U32, o, 0x38);
    F(U32, o, 0x650) = F(U32, o, 0x3c);
    F(S32, o, 0x660) = 0;
    fn_8020B538(o, 0.75f, 0.75f);
    if (F(S32, o, 0x24c) == 0) {
        F(S32, o, 0x250) = 1;
        fn_8020B34C(o);
    }
    F(F32, o, 0x534) = 0.0f;
    F(S32, o, 0x4b0) = F(GP(void), o, 0x410) != 0 ? 1 : 0;
    fn_800F4164(o);
    PORT_TEMP0(Vec3f, tan);
    tan = F(GP(Path), o, 0x410)->Tangent(F(F32, o, 0x428));
    fn_8020D3A0(&F(F32, o, 0x40), &tan, 2, 1, 1);
    char* key = fn_801E1E58(lbl_803D55F4, lbl_8035EB54, lbl_8035EB54);
    if (key != 0)
        F(GP(void), o, 0x69c) = fn_8026C3A4(fn_8026C034(), key, -1);
    if (F(GP(void), o, 0x69c) != 0) {
        float a = fn_8026BB1C(F(GP(void), o, 0x69c));
        float b = fn_8026BB1C(F(GP(void), o, 0x410));
        F(F32, o, 0x6a0) = a / b;
    } else {
        fn_8023AF58(o, 0.0f);
        F(F32, o, 0x6a0) = 1.0f;
    }
    fn_80205190(o, 0.5f);
    fn_802052A4(o, 0.5f);
    fn_802053BC(o, 0.5f);
    F(F32, o, 0x6b8) = 4.0f;
    F(F32, o, 0x6c0) = 0.3f;
    F(F32, o, 0x6c4) = 1.0f;
    F(F32, o, 0x6d0) = 23.0f;
    F(F32, o, 0x6d4) = 5.0f;
    F(F32, o, 0x6d8) = 1.5f;
    F(F32, o, 0x6dc) = 0.0f;
    F(S32, o, 0x6a4) = 0;
    F(F32, o, 0x6a8) = 0.0f;
    F(F32, o, 0x6bc) = 0.3f;
    F(F32, o, 0x6c8) = 0.6f;
    F(F32, o, 0x6cc) = 3.5f;
    for (int i = 0; i < 9; i++)
        F(F32, o, 0x6e0 + i * 4) = F(F32, o, 0x40 + i * 4);
    F(F32, o, 0x68c) = 0.5f;
    F(F32, o, 0x688) = 0.5f;
    F(S32, o, 0x704) = 0;
    F(S32, o, 0x690) = 0;
    ((Actor30*)o)->Slot11(1);
    fn_8020B5C8(o, 1);
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0x92620000,a1+0x24c=0,a1+0x69c=0,a1+0x58=0x3f000000,a1+0x60=0x3f400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0x92620000,a1+0x24c=1,a1+0x69c=0x92630000,a1+0x58=0x3f000000,a1+0x60=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_8026C3A4=0x92650000 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0x92620000,a1+0x24c=1,a1+0x69c=0,a1+0x58=0xbf000000,a1+0x60=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_8026C3A4=0 PPC_POKE=a1+0x574=0x92600000,0x92600000=0x92610000,a1+0x410=0,a1+0x24c=0,a1+0x69c=0x92630000,a1+0x58=0,a1+0x60=0
