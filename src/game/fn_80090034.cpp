// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=1,a1+0x774=2,a1+0x778=3,a1+0x77c=4,a1+0x780=5
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=6,a1+0x774=5,a1+0x778=4,a1+0x77c=3,a1+0x780=2
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=2,a1+0x774=1,a1+0x778=6,a1+0x77c=1,a1+0x780=3
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=3,a1+0x774=3,a1+0x778=3,a1+0x77c=3,a1+0x780=3
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=4,a1+0x774=5,a1+0x778=6,a1+0x77c=1,a1+0x780=2
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=7,a1+0x774=0,a1+0x778=1,a1+0x77c=6,a1+0x780=6
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=1,a1+0x774=2,a1+0x778=3,a1+0x77c=4,a1+0x780=5
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=2,a1+0x774=3,a1+0x778=4,a1+0x77c=5,a1+0x780=6
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=3,a1+0x774=4,a1+0x778=5,a1+0x77c=6,a1+0x780=1
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=4,a1+0x774=5,a1+0x778=6,a1+0x77c=1,a1+0x780=2
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=5,a1+0x774=6,a1+0x778=1,a1+0x77c=2,a1+0x780=3
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Vec3f3 { F32 x, y, z; };
extern "C" {
extern char lbl_80355A44[], lbl_8034BB90[];
extern F32 lbl_80355A54[1], lbl_80355A58[1], lbl_80355A5C[1], lbl_80355A60[1], lbl_80355A64[1], lbl_80355A68[1], lbl_80355A6C[1];
char* fn_80099780(char*, const char*, char*, char*, char*, int, float);   // create an effect by name; in a5=3
void fn_800DF4AC(char*, float);
void fn_800DF4B4(char*, int);
extern char lbl_80353768[], lbl_80353778[], lbl_8035378C[], lbl_8035379C[], lbl_803537B0[], lbl_803537C0[];
}

// Spawns up to five groups of the floater effects around the actor (modes p+0x770/0x774/0x778/0x77c/0x780 pick one of six
// names; the first group at the actor, the others at (+-K, 0, +-K) offsets); each effect gets the scale p+0x784 and the id p+0x76c.
// A failed creation ends the function.
static inline const char* Name(int m) {
    switch (m - 0) {
    case 1: return lbl_80353768;
    case 2: return lbl_80353778;
    case 3: return lbl_8035378C;
    case 4: return lbl_8035379C;
    case 5: return lbl_803537B0;
    case 6: return lbl_803537C0;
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

extern "C" void fn_80090034(char* p) {
    if (!Spawn(p, F(int, p, 0x770), p + 0x34, lbl_80355A54[0])) return;
    PORT_TEMP0(Vec3f3, a);
    a.x = F(float, p, 0x34) - lbl_80355A58[0]; a.y = F(float, p, 0x38); a.z = F(float, p, 0x3c) - lbl_80355A58[0];
    if (!Spawn(p, F(int, p, 0x774), (char*)&a, lbl_80355A5C[0])) return;
    PORT_TEMP0(Vec3f3, b);
    b.x = F(float, p, 0x34) + lbl_80355A58[0]; b.y = F(float, p, 0x38); b.z = F(float, p, 0x3c) + lbl_80355A58[0];
    if (!Spawn(p, F(int, p, 0x778), (char*)&b, lbl_80355A60[0])) return;
    PORT_TEMP0(Vec3f3, c);
    c.x = F(float, p, 0x34) - lbl_80355A64[0]; c.y = F(float, p, 0x38); c.z = F(float, p, 0x3c) - lbl_80355A64[0];
    if (!Spawn(p, F(int, p, 0x77c), (char*)&c, lbl_80355A68[0])) return;
    PORT_TEMP0(Vec3f3, d);
    d.x = F(float, p, 0x34) + lbl_80355A64[0]; d.y = F(float, p, 0x38); d.z = F(float, p, 0x3c) + lbl_80355A64[0];
    Spawn(p, F(int, p, 0x780), (char*)&d, lbl_80355A6C[0]);
}
