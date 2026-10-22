// ppcdiff-plain: off random entry counts (+0x18, +0x34) loop past the step limit; steered below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x80405800=1,0x81000018=2,0x8100001c=0x82000000,0x81000020=0x3f000000,0x81000024=0x82000100,0x81000028=0x41200000,0x82000058=0x3f800000,0x82000158=0x40000000,0x81000034=2,0x81000038=0x82000200,0x81000040=0x82000300
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x80405800=1,0x81000018=2,0x8100001c=0x82000000,0x81000020=0x3f000000,0x81000024=0x82000100,0x81000028=0x41200000,0x82000058=0x3f800000,0x82000158=0x40000000,0x81000034=2,0x81000038=0x82000200,0x81000040=0x82000300,0x804057FC=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x80405800=1,0x81000018=2,0x8100001c=0x82000000,0x81000020=0x3f000000,0x81000024=0x82000100,0x81000028=0x41200000,0x82000058=0x3f800000,0x82000158=0x40000000,0x81000034=2,0x81000038=0x82000200,0x81000040=0x82000300,0x804057FC=0x41a00000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x80405800=1,0x81000018=2,0x8100001c=0x82000000,0x81000020=0x3f000000,0x81000024=0x82000100,0x81000028=0x41200000,0x82000058=0x3f800000,0x82000158=0x40000000,0x81000034=2,0x81000038=0x82000200,0x81000040=0x82000300,0x804057FC=0x41f00000
// ppcdiff-run: PPC_POKE=0x80405800=0
#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Lt { F32 x, y, z, w; };
struct E { Lt c; V3 pos; char pad[0x58 - 0x1c]; F32 r; };
struct It { GP(E) e; F32 f; };
struct O { char pad[0x18]; U32 n1; It a[1]; };
extern "C" {
extern S32 lbl_80405800;
extern F32 lbl_804057FC;
void fn_801BDAC0(void*, V3*, V3*);
}
extern "C" void fn_80278618(char* o, int flag, void* d)
{
    if (lbl_80405800) {
        for (unsigned i = 0; i < *(U32*)(o + 0x18); i++) {
            E* e = *(GP(E)*)(o + 0x1c + i * 8);
            float f = *(F32*)(o + 0x20 + i * 8);
            PORT_TEMP0(V3, pos); pos = e->pos;
            Lt c = e->c;
            float t = e->r * e->r * f;
            if (flag == 0 || !(t >= lbl_804057FC)) {
                V3 col;
                col.x = c.x;
                col.y = c.y;
                col.z = c.z;
                PORT_TEMP0(V3, col2); col2 = col;
                fn_801BDAC0(d, &pos, &col2);
            }
        }
        for (unsigned i = 0; i < *(U32*)(o + 0x34); i++) {
            E* e = *(GP(E)*)(o + 0x38 + i * 8);
            PORT_TEMP0(V3, pos); pos = e->pos;
            Lt c = e->c;
            V3 col;
            col.x = c.x;
            col.y = c.y;
            col.z = c.z;
            PORT_TEMP0(V3, col2); col2 = col;
            fn_801BDAC0(d, &pos, &col2);
        }
    }
}
