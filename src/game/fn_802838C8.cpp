#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
struct Ent { F32 a; F32 m; F32 b; char pad1[0xc]; unsigned char z; char pad2[0xb]; };
struct It { char pad[0xc]; U16 c; U16 e; char pad1[0x38]; F32 f48; char pad2[8]; S32 f54; char pad3[8]; Ent ent[6]; };
extern "C" {
int fn_802B7ED0(void);
int fn_802B7ED8(void);
short fn_802B7A88(int, int, float);
int fn_802B85E0(void);
void* fn_802B7EE4(void);
int fn_802B7F44(void*, int);
}
extern "C" void fn_802838C8(It* it)
{
    S16 r;
    switch (it->c) {
    case 0xfffe:
        r = fn_802B7ED8();
        if (r == 0) r = fn_802B85E0();
        it->c = r; it->e = r;
        break;
    case 0xfffd:
        r = fn_802B7ED0();
        if (r == 0) r = fn_802B85E0();
        it->c = r; it->e = r;
        break;
    case 0xfffc:
        r = fn_802B7A88(0, 0, 1.0f);
        if (r == 0) r = fn_802B85E0();
        it->c = r; it->e = r;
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
    if (it->f54 & 8) it->f48 = -9.8f;
    for (int k = 0; k < 6; k++) {
        F32* m = &it->ent[k].m;
        if (it->ent[k].z == 0) {
            m[-1] *= 3.0f;
            m[1] *= 3.0f;
        }
    }
}
