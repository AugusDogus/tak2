// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_RET=fn_80087670=0
// ppcdiff-run: --sane PPC_RET=fn_80087670=0x92000000,fn_80190C20=1 PPC_VRET=1
// ppcdiff-run: --sane PPC_RET=fn_80087670=0x92000000,fn_80190C20=0 PPC_VRET=1 PPC_ARGS=a3=0,a4=0
// ppcdiff-run: --sane PPC_RET=fn_80087670=0x92000000,fn_80190C20=0 PPC_VRET=0
// ppcdiff-run: --sane PPC_RET=fn_80087670=0x92000000,fn_80190C20=1 PPC_VRET=0
// ppcdiff-run: --sane PPC_RET=fn_80087670=0x92000000,fn_80190C20=1 PPC_VRET=1 PPC_ARGS=a4=0x92100000 PPC_POKE=0x92100000=0
// ppcdiff-run: --sane PPC_RET=fn_80087670=0x92000000,fn_80190C20=1 PPC_VRET=1 PPC_ARGS=a4=0x92100000 PPC_POKE=0x92100000=0x41000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803587B0[];              // a type name
int fn_800875B8(const char*);            // type id by name, -1 if none
int fn_80087624(U32* out, const char* name);   // out a1=1   (class flags by name)
struct Actor;
Actor* fn_80087670(const char* name);    // create an actor of a type
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
int fn_80190C20(const char*, const char*);   // strcmp
int fn_80190DEC(char*, const char*);    // strcpy
int fn_801D5974(void*, const char*, int);
void fn_8020206C(Actor*, const char*);
void fn_802020A8(Actor*, const char*);
int fn_802020E4(void* unused, const char* s);
void fn_8023B620(Actor*, Vec3f*, Mtx33*);  // in a2=3 a3=9   place with a rotation matrix
}
struct Actor {
    char pad[0x30];
    VS6(a)
    virtual void Destroy(S32 how);       // 6
    VS8(b) VS8(c) VS8(d) VS8(e) VS6(f)
    virtual S32 Init();                  // 45
};
static inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c;
    r.m[1] = 0.0f;
    r.m[2] = -s;
    r.m[3] = 0.0f;
    r.m[4] = 1.0f;
    r.m[5] = 0.0f;
    r.m[6] = s;
    r.m[7] = 0.0f;
    r.m[8] = c;
}
// Spawns an actor of class `type` at pos, turned by yaw about the vertical axis, with the given model, an optional
// second name, the caller's word in +0x408 and an optional script name for its model (+0x80). When its Init
// (virtual 45) fails it is destroyed (and 0 is returned, after the original's stray calls on the null pointer);
// otherwise the class name (+0x1b8), type id (+0x1fc) and class flags (+0x10) are set. Class lbl_803587B0 gets its
// type name as the model.
extern "C" Actor* fn_80099780(const char* type, const char* model, const char* name2, const char* script, Vec3f* pos, float yaw, U32 word)
{
    Actor* o = fn_80087670(type);
    if (o == 0) return 0;
    PORT_TEMP0(Mtx33, m);
    SetRotY(m, yaw);
    fn_8023B620(o, pos, &m);
    fn_8020206C(o, model);
    fn_802020A8(o, model);
    if (name2 != 0) fn_802020E4(o, name2);
    F(U32, o, 0x408) = word;
    if (o->Init() == 0) {
        o->Destroy(3);
        o = 0;
    } else {
        fn_80190DEC((char*)o + 0x1b8, type);
        F(S32, o, 0x1fc) = fn_800875B8(type);
        PORT_TEMP0(U32, flags);
        fn_80087624(&flags, type);
        F(U32, o, 0x10) |= flags;
        if (script != 0 && F(U8, script, 0) != 0) fn_801D5974(F(GP(void), o, 0x80), script, 0);
    }
    if (fn_80190C20(type, lbl_803587B0) == 0) fn_8020206C(o, type);
    return o;
}
