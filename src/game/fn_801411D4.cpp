// ppcdiff-run: --sane PPC_VRET=0xa
// ppcdiff-run: --sane PPC_VRET=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0x92200000,0x92105bc4=0x92300000,0x92300080=0,0x920000f0=0x92400000
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern U32 lbl_8040706C;
extern const F32 lbl_80406F8C;           // radians to degrees
extern char lbl_803D5340[];              // message hub
void fn_800FE714(void*, int, float, float);
void fn_8010F194(void*, void*);
void fn_801187FC(char*, int, int, int, int, int);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
void fn_801B74A0(Vec3f*, Vec3f*, float, float);   // in a1=3 out a2=3   (direction of a heading in degrees)
void fn_801CA6EC(void*, int, void*, void*, void*);   // post a message
void fn_801E2328(char*, Vec3f*);         // in a2=3
void fn_801E3D78(char*, int);
char* fn_8021467C(void*, int);           // camera mode object by id
}
struct CamMode { char pad[0xc]; VS4(a) virtual S32 Id(); };
// Start of the carry state (s; owner at +0, carried object at owner +0x6364, body at +0xf0): saves the object's
// +0x128 in +0x130 and replaces it, marks it carried (+0x4f4), links the state data, plays sound 0x1800, posts
// message 0x20019 with the owner and the object's brain (+0x194), places the object 0.75 ahead of the owner along
// its heading (+0x36c), zeroes the object's velocity (+0x64), sets flag 2 of +0x134, attaches the two hand
// anchors and, in camera mode 0xa, remembers that mode's +0x160 in +0x138 and retunes it.
extern "C" void fn_801411D4(char* s)
{
    F(S32, s, 0x13c) = 0;
    char* own = F(GP(char), s, 0);
    F(U32, s, 0x130) = F(U32, F(GP(char), own, 0x6364), 0x128);
    F(U32, F(GP(char), own, 0x6364), 0x128) = lbl_8040706C;
    F(S32, F(GP(char), F(GP(char), s, 0), 0x6364), 0x4f4) = 1;
    fn_8010F194(F(GP(char), s, 0), s + 8);
    fn_801187FC(F(GP(char), s, 0), 0x1800, 0, 0, 0, 1);
    own = F(GP(char), s, 0);
    char* obj = F(GP(char), own, 0x6364);
    fn_801CA6EC(lbl_803D5340, 0x20019, 0, own, obj != 0 ? obj + 0x194 : (char*)0);
    own = F(GP(char), s, 0);
    Vec3f v = F(Vec3f, F(GP(char), own, 0x6364), 0x34);
    fn_801B74A0((Vec3f*)(own + 0x34), &v, F(F32, own, 0x36c) * lbl_80406F8C, 0.75f);
    fn_801E2328(F(GP(char), F(GP(char), s, 0), 0x6364), &v);
    obj = F(GP(char), F(GP(char), s, 0), 0x6364);
    F(F32, obj, 0x64) = 0.0f;
    F(F32, obj, 0x6c) = 0.0f;
    F(F32, obj, 0x68) = 0.0f;
    F(U32, s, 0x134) |= 2;
    char* b = F(GP(char), s, 0xf0);
    fn_80140B64(b + 0x128, b + 0x19c);
    b = F(GP(char), s, 0xf0);
    fn_80140BC0(b + 0x128, b + 0x568);
    F(S32, F(GP(char), F(GP(char), s, 0), 0x6364), 0x4fc) = 0;
    fn_801E3D78(F(GP(char), F(GP(char), s, 0), 0x6364), 1);
    char* cam = F(GP(char), F(GP(char), s, 0), 0x5bc4);
    CamMode* m = F(GP(CamMode), cam, 0x80);
    S32 id = m == 0 ? 0 : m->Id();
    if (id == 0xa) {
        char* mo = fn_8021467C(cam + 0x70, 0xa);
        F(F32, s, 0x138) = F(F32, mo, 0x160);
        fn_800FE714(mo, 0, -3.5f, 3.38999991291338e+38f);
    }
}
