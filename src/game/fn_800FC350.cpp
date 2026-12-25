#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0
// ppcdiff-run: --sane PPC_VRET=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_VRET=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F88;           // degrees -> radians
extern const F32 lbl_80406F8C;           // radians -> degrees
extern GP(char) lbl_8040572C;               // camera table
extern char lbl_803C60B0[];              // breadcrumb table
void* memset(void*, int, unsigned);
void fn_800F6C7C(char*, float, float, float, Vec3f*, Vec3f*, float, int);   // in a2=3 out a3=3
void fn_800FA600(void*, Vec3f*, float, int);   // out a2=3   focus point of the view
void fn_802152D8(char*);
}
struct Actor { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
// Resets the follow camera of a player view slot (v; player +0x10): the player's camera flags are cleared, the
// focus point (+0x3c, also +0x48) is recomputed, the camera yaw (+0x28) is set to the player's heading
// (also kept in radians at +0x174) and the camera placed behind it; the camera manager is reset, the player's
// centre kept in +0x7c, the breadcrumb table cleared and the distance limits +0xec / +0xf4 set to 16 / 20.
// typed view fields: stores to them do not alias the small-data globals, whose loads then move up as in the original
struct View { char p0[0x48]; Vec3f prev; char p54[0x7c - 0x54]; Vec3f centre; char p88[0xbc - 0x88]; F32 fbc; char pc0[0xec - 0xc0]; F32 fec; F32 ff0; F32 ff4; char pf8[0x174 - 0xf8]; F32 yawDeg; };
extern "C" void fn_800FC350(char* v)
{
    char* pl = F(GP(char), v, 0x10);
    if (pl == 0) return;
    F(U32, F(GP(char), pl, 0x80), 0x104) &= ~0x200u;
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, unused);
    Vec3f* pos = &F(Vec3f, v, 0x3c);
    Vec3f* ang = &F(Vec3f, v, 0x24);
    fn_800FA600(v, &p, 0.0333f, 1);
    *pos = p;
    F(U32, v, 0x14) &= ~0x4000000u;
    ang->y = F(F32, F(GP(char), v, 0x10), 0x36c) * lbl_80406F8C;
    fn_800F6C7C(v, F(F32, v, 0xfc), ang->y, F(F32, v, 0x104), &p, (Vec3f*)(v + 0x30), 0.033f, 1);
    View* vw = (View*)v;
    vw->yawDeg = ang->y * lbl_80406F88;
    vw->prev = *pos;
    vw->fbc = 0.0f;
    fn_802152D8(lbl_8040572C);
    F(S32, lbl_8040572C, 0x84) = 0;
    vw->centre = *((Actor*)F(GP(char), v, 0x10))->Centre();
    memset(lbl_803C60B0, 0, 0x320);
    vw->fec = 16.0f;
    vw->ff4 = 20.0f;
}
