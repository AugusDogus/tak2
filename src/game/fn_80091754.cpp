#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=14,a1+0x778=15,a1+0x77c=16,a1+0x780=17
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=14,a1+0x774=15,a1+0x778=16,a1+0x77c=17,a1+0x780=18
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=15,a1+0x774=16,a1+0x778=17,a1+0x77c=18,a1+0x780=13
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=16,a1+0x774=17,a1+0x778=18,a1+0x77c=13,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=17,a1+0x774=18,a1+0x778=13,a1+0x77c=14,a1+0x780=15
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=18,a1+0x774=13,a1+0x778=14,a1+0x77c=15,a1+0x780=16
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=14,a1+0x778=15,a1+0x77c=16,a1+0x780=17
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=18,a1+0x774=17,a1+0x778=16,a1+0x77c=15,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=14,a1+0x774=13,a1+0x778=18,a1+0x77c=13,a1+0x780=15
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=15,a1+0x774=15,a1+0x778=15,a1+0x77c=15,a1+0x780=15
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=16,a1+0x774=17,a1+0x778=18,a1+0x77c=13,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=19,a1+0x774=12,a1+0x778=13,a1+0x77c=18,a1+0x780=18
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=13,a1+0x774=14,a1+0x778=15,a1+0x77c=16,a1+0x780=17
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=14,a1+0x774=15,a1+0x778=16,a1+0x77c=17,a1+0x780=18
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=15,a1+0x774=16,a1+0x778=17,a1+0x77c=18,a1+0x780=13
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=16,a1+0x774=17,a1+0x778=18,a1+0x77c=13,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=17,a1+0x774=18,a1+0x778=13,a1+0x77c=14,a1+0x780=15
#define F(T, p, off) PORT_F(T, p, off)
struct Vec3f3 { F32 x, y, z; };
extern "C" {
extern char lbl_80355A44[], lbl_8034BB90[];
extern F32 lbl_80355A8C[1], lbl_80355A90[1], lbl_80355A94[1], lbl_80355A98[1], lbl_80355A9C[1], lbl_80355AA0[1], lbl_80355AA4[1];
char* fn_80099780(char*, const char*, char*, char*, char*, int, float);   // create an effect by name; in a5=3
void fn_800DF4AC(char*, float);
void fn_800DF4B4(char*, int);
extern char lbl_803538EC[], lbl_803538FC[], lbl_80353910[], lbl_80353920[], lbl_80353934[], lbl_80353944[];
}

// Spawns up to five groups of the floater effects around the actor (modes p+0x770/0x774/0x778/0x77c/0x780 pick one of six
// names; the first group at the actor, the others at (+-K, 0, +-K) offsets); each effect gets the scale p+0x784 and the id p+0x76c.
// A failed creation ends the function.
static inline const char* Name(int m) {
    switch (m - 12) {
    case 1: return lbl_803538EC;
    case 2: return lbl_803538FC;
    case 3: return lbl_80353910;
    case 4: return lbl_80353920;
    case 5: return lbl_80353934;
    case 6: return lbl_80353944;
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

extern "C" void fn_80091754(char* p) {
    if (!Spawn(p, F(int, p, 0x770), p + 0x34, lbl_80355A8C[0])) return;
    PORT_TEMP0(Vec3f3, a);
    a.x = F(float, p, 0x34) - lbl_80355A90[0]; a.y = F(float, p, 0x38); a.z = F(float, p, 0x3c) - lbl_80355A90[0];
    if (!Spawn(p, F(int, p, 0x774), (char*)&a, lbl_80355A94[0])) return;
    PORT_TEMP0(Vec3f3, b);
    b.x = F(float, p, 0x34) + lbl_80355A90[0]; b.y = F(float, p, 0x38); b.z = F(float, p, 0x3c) + lbl_80355A90[0];
    if (!Spawn(p, F(int, p, 0x778), (char*)&b, lbl_80355A98[0])) return;
    PORT_TEMP0(Vec3f3, c);
    c.x = F(float, p, 0x34) - lbl_80355A9C[0]; c.y = F(float, p, 0x38); c.z = F(float, p, 0x3c) - lbl_80355A9C[0];
    if (!Spawn(p, F(int, p, 0x77c), (char*)&c, lbl_80355AA0[0])) return;
    PORT_TEMP0(Vec3f3, d);
    d.x = F(float, p, 0x34) + lbl_80355A9C[0]; d.y = F(float, p, 0x38); d.z = F(float, p, 0x3c) + lbl_80355A9C[0];
    Spawn(p, F(int, p, 0x780), (char*)&d, lbl_80355AA4[0]);
}
