// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=0xe,a1+0x448=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=0xe,a1+0x448=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0x3f800000,a1+0x448=1,a1+0x454=0x3f800000,a1+0x450=0x3a83126f,0x92000038=0xc2c80000
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0x3f800000,a1+0x448=1,a1+0x454=0x3f800000,a1+0x450=0x461c4000,0x92000038=0xc2c80000
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0x3f800000,a1+0x448=1,a1+0x454=0x3f800000,0x92000038=0x42c80000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8035B32C[];              // sound name
void fn_8010F2C8(char*, Vec3f*, float, float, float);   // lift the player
void fn_801C0BD0(char*, char*, char*, float, float);   // sound on an object
}
struct Body { VS8(a) VS6(b) virtual char* Shape(); };   // slot 14
// Updraft of a vent (s) on the player pl while the player's glider is open (meter +0x5bf8 in mode 0xe, or its
// +0xc0 above 0): the vent's loop sound starts (+0x448) and the player is lifted by (top of the vent - player
// height) * +0x454, at most +0x450, with the player's height above the vent's bottom and the vent's height
// passed along. The vent's top / bottom come from its shape (+0x190).
extern "C" void fn_800ACC68(char* s, char* pl)
{
    char* m = F(GP(char), pl, 0x5bf8);
    bool open = false;
    if (F(S32, m, 0x1b0) == 0xe || F(S32, m, 0x1b8) == 0xe || !OLe(F(F32, m, 0xc0), 0.0f)) open = true;
    if (!open) return;
    if (F(S32, s, 0x448) == 0) fn_801C0BD0(lbl_8035B32C, s, s + 0x448, 0.3f, 0.0f);
    Body* body = (Body*)(s + 0x190);
    float y0 = F(F32, F(GP(char), body->Shape(), 0x24), 4);
    float top = y0 + F(F32, body->Shape(), 0x14);
    float lift = (top - F(F32, pl, 0x38)) * F(F32, s, 0x454);
    if (OLe(lift, 0.0f)) return;
    if (!OLe(lift, F(F32, s, 0x450))) lift = F(F32, s, 0x450);
    float y1 = F(F32, F(GP(char), body->Shape(), 0x24), 4);
    float bottom = y1 + F(F32, body->Shape(), 8);
    fn_8010F2C8(pl, (Vec3f*)(s + 0x34), lift, F(F32, pl, 0x38) - bottom, top - F(F32, s, 0x38));
}
