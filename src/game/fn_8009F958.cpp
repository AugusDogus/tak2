#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=1507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=3007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=4507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=6007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=7507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=9007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=10507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=12007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=13507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0
// ppcdiff-plain: off the node list is random memory (endless walks); the runs build a three-node list
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern U32 lbl_803D5270;                 // time in ms
void fn_801BDBF0(void* a, void* b, int c, int d, int e);   // in a1=3 a2=3   debug box
void fn_80229490(void* p, int v);
void fn_80239E6C(char*, Vec3f*, Vec3f*, int);   // out a2=3 a3=3   model bounds
void fn_80241E34(char* n, int j, int flag);
void fn_8024F700(char* n, int k, int flag);
}
static inline char* Next(char* n)
{
    char* c = F(GP(char), n, 0);
    if (c != 0) return c;
    return F(GP(char), n, 0x17c);
}
// Debug display of an object's model (o): the collision shape +0x138 is drawn when +0x450 is set, the model's
// bounds as a box, and the nodes of the model (+0xa0) cycle every 1.5 s through: all node frames, all node
// shapes, nothing, then each node on its own (frame, then shape).
extern "C" void fn_8009F958(char* o)
{
    if (F(S32, o, 0x450) != 0) fn_80229490(o + 0x138, 0);
    char* m = F(GP(char), o, 0xa0);
    if (m == 0) return;
    PORT_TEMP0(Vec3f, lo);
    PORT_TEMP0(Vec3f, hi);
    fn_80239E6C(m, &lo, &hi, 0);
    fn_801BDBF0(&lo, &hi, 0, 0, 6);
    S32 cnt = 0;
    char* n;
    for (n = F(GP(char), F(GP(char), o, 0xa0), 0); n != 0; n = Next(n)) cnt++;
    if (cnt == 0) return;
    U32 k = (lbl_803D5270 / 1500) % (U32)(cnt * 2 + 3);
    S32 i = 0;
    if (k == 0) {
        for (n = F(GP(char), F(GP(char), o, 0xa0), 0); n != 0; n = Next(n)) fn_80241E34(n, i++, 0);
    } else if (k == 1) {
        for (n = F(GP(char), F(GP(char), o, 0xa0), 0); n != 0; n = Next(n)) fn_8024F700(n, i++, 0);
    } else if (k != 2) {
        k -= 3;
        S32 idx = (S32)(k >> 1);
        for (n = F(GP(char), F(GP(char), o, 0xa0), 0); n != 0; n = Next(n), i++) {
            if (idx == i) {
                if ((k & 1) == 0) fn_80241E34(n, idx, 1);
                else fn_8024F700(n, i, 1);
                return;
            }
        }
    }
}
