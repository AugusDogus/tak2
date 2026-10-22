// ppcdiff-run: PPC_POKE=a1+0xc=0x92000000,0x92000000=0x92100000,0x921000c0=7,0x91ffffcc=7 PPC_ARGS=a2=0
// ppcdiff-run: PPC_POKE=a1+0xc=0x92000000,0x92000034=0x92100000,0x921000c0=9,0x92000000=9 PPC_ARGS=a2=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0xc=0x92000000,0x92000034=0x92100000,0x921000c0=9,0x92000000=9,a4+0=0x3f800000,a4+4=0x40000000,a4+8=0x40400000,a1+0x14=0x40a00000 PPC_ARGS=a2=1
#include "port/types.h"
extern "C" { int fn_8018E650(char* d, const char* f, ...); int fn_801C1B80(int g, const char* b, ...); void fn_80241530(void* o, int a, int b, int c, void* v); extern char lbl_803807F8[]; extern int lbl_804056A0; }
struct V { F32 x, y, z; };
struct E { char pad[0xc0]; S32 c0; char pad2[0x14]; S32 cd8; };
struct O { S32 p0; GP(const char) name; S32 c8; GP(char) pc; S32 p10; F32 f14; };   // f14 at +0x14 (was declared at +0x10)
extern "C" int fn_8023EB18(O* o, int i, int a, V* v) {
    E* e = *(GP(E)*)(o->pc + i * 0x34);
    int prev = *(S32*)(o->pc + i * 0x34 - 0x34);
    if (e->c0 != prev) {
        char buf[0x80];
        fn_8018E650(buf, lbl_803807F8, i - 1, (char*)o->name, i);   // "Bone %d of chain %s is not the parent of bone %d.\n"
        fn_801C1B80(lbl_804056A0, buf);
        return 0;
    }
    fn_80241530(o, a, e->cd8, 0, v);
    V s;
    s.z = v->z * v->z; s.x = v->x * v->x; s.y = v->y * v->y;
    float t = s.x + s.y + s.z;
    if (t > o->f14) o->f14 = t;
    return 1;
}
