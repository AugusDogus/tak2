// ppcdiff-run: --sane PPC_POKE=a1+0x198=0xffffffff
// ppcdiff-run: --sane PPC_POKE=a1+0x198=0
// ppcdiff-run: --sane PPC_POKE=a1+0x198=5
// ppcdiff-run: --sane PPC_POKE=a1+0x198=0x27
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=a1+0x198=3,0x92000000=0x3f800000,0x92000004=0x40000000,0x92000008=0x40400000,0x803C60DC=0x3f800000,0x803C60E0=0x40000000,0x803C60E4=0x40400000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x198=7
// ppcdiff-plain: off the ring cursor +0x198 is random (the record would lie outside the table)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_803C60B4[];              // breadcrumb table: 40 records of 0x14 bytes {used (-4), position, serial (+0xc)}
}
// Drops a breadcrumb for the follower (o: ring cursor +0x198, -1 when empty; serial +0x19c) at p: the first one
// goes to record 0; later ones are only added once p is at least 0.25 away from the previous record, and the
// cursor wraps after 40 records.
extern "C" void fn_800F7288(char* o, Vec3f* p)
{
    char* tab = lbl_803C60B4;
    S32 idx = F(S32, o, 0x198);
    if (idx == -1) {
        F(Vec3f, tab, 0) = *p;
        F(S32, tab, -4) = 1;
        F(S32, tab, 0xc) = F(S32, o, 0x19c);
        F(S32, o, 0x198) = 1;
        F(S32, o, 0x19c) = F(S32, o, 0x19c) + 1;
        return;
    }
    S32 prev = idx - 1;
    if (prev < 0) prev = 0x27;
    float px = p->x, py = p->y, pz = p->z;
    float dx = px - F(F32, tab, prev * 0x14), dy = py - F(F32, tab, prev * 0x14 + 4), dz = pz - F(F32, tab, prev * 0x14 + 8);
    if (OLt(dx * dx + dy * dy + dz * dz, 0.0625f)) return;
    F(F32, tab, idx * 0x14) = px;
    F(F32, tab, idx * 0x14 + 8) = pz;
    F(F32, tab, idx * 0x14 + 4) = py;
    F(S32, tab, F(S32, o, 0x198) * 0x14 - 4) = 1;
    F(S32, tab, F(S32, o, 0x198) * 0x14 + 0xc) = F(S32, o, 0x19c);
    S32 n = F(S32, o, 0x198) + 1;
    F(S32, o, 0x19c) = F(S32, o, 0x19c) + 1;
    F(S32, o, 0x198) = n % 0x28;
}
