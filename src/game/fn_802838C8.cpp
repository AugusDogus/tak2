#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
struct Ent { F32 a; char pad[0x10]; unsigned char z; char pad2[0x13]; };
struct It { char pad[0xc]; U16 c; U16 e; char pad1[0x44]; S32 f54; };
extern "C" {
extern F32 lbl_80383930[];
extern F32 lbl_80383934[];
extern F32 lbl_80383938[];
short fn_802B7ED0(void);
short fn_802B7ED8(void);
int fn_802B7A88(int, int, float);
short fn_802B85E0(void);
void* fn_802B7EE4(void);
short fn_802B7F44(void*, int);
}
extern "C" void fn_802838C8(It* it)
{
    int r;
    switch (it->c) {
    case 0xfffd:
        r = fn_802B7ED0();
        goto fix;
    case 0xfffe:
        r = fn_802B7ED8();
        goto fix;
    case 0xfffc:
        r = fn_802B7A88(0, 0, lbl_80383930[0]);
    fix:
        if (r == 0) r = fn_802B85E0();
        it->e = r;
        it->c = r;
        break;
    case 0xffff:
        it->c = fn_802B85E0();
        it->e = fn_802B85E0();
        break;
    default:
        it->c = fn_802B7F44(fn_802B7EE4(), it->c);
        it->e = fn_802B7F44(fn_802B7EE4(), it->e);
        break;
    }
    if (it->f54 & 8) *(F32*)((char*)it + 0x48) = lbl_80383934[0];
    {
        char* p = (char*)it + 0x64;
        for (int k = 0; k < 6; k++) {
            if (*(unsigned char*)(p + 0x14) == 0) {
                *(F32*)(p - 4) = *(F32*)(p - 4) * lbl_80383938[0];
                *(F32*)(p + 4) = *(F32*)(p + 4) * lbl_80383938[0];
            }
            p += 0x24;
        }
    }
}
