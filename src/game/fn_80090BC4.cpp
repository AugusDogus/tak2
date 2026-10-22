// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=6,a1+0x774=6,a1+0x778=6,a1+0x77c=6,a1+0x780=6
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=7,a1+0x774=7,a1+0x778=7,a1+0x77c=7,a1+0x780=7
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=8,a1+0x774=8,a1+0x778=8,a1+0x77c=8,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=10,a1+0x774=10,a1+0x778=10,a1+0x77c=10,a1+0x780=10
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=11,a1+0x774=11,a1+0x778=11,a1+0x77c=11,a1+0x780=11
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=12,a1+0x774=12,a1+0x778=12,a1+0x77c=12,a1+0x780=12
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=13,a1+0x778=13,a1+0x77c=13,a1+0x780=13
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=7,a1+0x774=8,a1+0x778=9,a1+0x77c=10,a1+0x780=11
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=12,a1+0x774=11,a1+0x778=10,a1+0x77c=9,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=8,a1+0x774=7,a1+0x778=12,a1+0x77c=7,a1+0x780=9
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=9,a1+0x774=9,a1+0x778=9,a1+0x77c=9,a1+0x780=9
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=10,a1+0x774=11,a1+0x778=12,a1+0x77c=7,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=6,a1+0x778=7,a1+0x77c=12,a1+0x780=12
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=7,a1+0x774=8,a1+0x778=9,a1+0x77c=10,a1+0x780=11
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=8,a1+0x774=9,a1+0x778=10,a1+0x77c=11,a1+0x780=12
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=9,a1+0x774=10,a1+0x778=11,a1+0x77c=12,a1+0x780=7
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=10,a1+0x774=11,a1+0x778=12,a1+0x77c=7,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=11,a1+0x774=12,a1+0x778=7,a1+0x77c=8,a1+0x780=9
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Vec3f3 { F32 x, y, z; };
extern "C" {
extern char lbl_80355A44[], lbl_8034BB90[];
extern F32 lbl_80355A70[1], lbl_80355A74[1], lbl_80355A78[1], lbl_80355A7C[1], lbl_80355A80[1], lbl_80355A84[1], lbl_80355A88[1];
char* fn_80099780(char*, const char*, char*, char*, char*, int, float);   // create an effect by name; in a5=3
void fn_800DF4AC(char*, float);
void fn_800DF4B4(char*, int);
extern char lbl_803537F8[], lbl_80353808[], lbl_8035381C[], lbl_8035382C[], lbl_80353840[], lbl_80353850[];
}

// Spawns up to five groups of the floater effects around the actor (modes p+0x770/0x774/0x778/0x77c/0x780 pick one of six
// names; the first group at the actor, the others at (+-K, 0, +-K) offsets); each effect gets the scale p+0x784 and the id p+0x76c.
// A failed creation ends the function.
static inline const char* Name(int m) {
    switch (m - 6) {
    case 1: return lbl_803537F8;
    case 2: return lbl_80353808;
    case 3: return lbl_8035381C;
    case 4: return lbl_8035382C;
    case 5: return lbl_80353840;
    case 6: return lbl_80353850;
    }
    return 0;
}

static inline int Spawn(char* p, int mode, char* pos, float scale) {
    const char* n = Name(mode);
    if (n == 0) return 1;
    char* o = fn_80099780(lbl_80355A44, n, lbl_8034BB90, lbl_8034BB90, pos, -1, scale);
    if (o == 0) return 0;
    fn_800DF4AC(o, F(float, p, 0x784));
    fn_800DF4B4(o, F(int, p, 0x76c));
    return 1;
}

extern "C" void fn_80090BC4(char* p) {
    if (!Spawn(p, F(int, p, 0x770), p + 0x34, lbl_80355A70[0])) return;
    PORT_TEMP0(Vec3f3, a);
    a.x = F(float, p, 0x34) - lbl_80355A74[0]; a.y = F(float, p, 0x38); a.z = F(float, p, 0x3c) - lbl_80355A74[0];
    if (!Spawn(p, F(int, p, 0x774), (char*)&a, lbl_80355A78[0])) return;
    PORT_TEMP0(Vec3f3, b);
    b.x = F(float, p, 0x34) + lbl_80355A74[0]; b.y = F(float, p, 0x38); b.z = F(float, p, 0x3c) + lbl_80355A74[0];
    if (!Spawn(p, F(int, p, 0x778), (char*)&b, lbl_80355A7C[0])) return;
    PORT_TEMP0(Vec3f3, c);
    c.x = F(float, p, 0x34) - lbl_80355A80[0]; c.y = F(float, p, 0x38); c.z = F(float, p, 0x3c) - lbl_80355A80[0];
    if (!Spawn(p, F(int, p, 0x77c), (char*)&c, lbl_80355A84[0])) return;
    PORT_TEMP0(Vec3f3, d);
    d.x = F(float, p, 0x34) + lbl_80355A80[0]; d.y = F(float, p, 0x38); d.z = F(float, p, 0x3c) + lbl_80355A80[0];
    Spawn(p, F(int, p, 0x780), (char*)&d, lbl_80355A88[0]);
}
