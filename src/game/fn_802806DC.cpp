#include "port/types.h"
struct P { S32 w0; S32 a[2]; char padp[8]; S32 i14, i18; char pad[0x20 - 0x1c]; char name[0x14]; };
struct O {
    char pad0;
    unsigned char b1;
    U16 h2;
    char pad[0x10 - 4];
    F32 m[16];
    char pad1[0x50 - 0x50];
    F32 v50[3];
    F32 f5c;
    F32 v60[3];
    F32 v6c[3];
    S32 i78;
    char pad2[0x8c - 0x7c];
    F32 f8c;
    S32 i90;
    GP(P) p94;
};
extern "C" {
extern F32 lbl_80383790[];
extern F32 lbl_80383794[];
extern char lbl_80383780[];
void* memset(void*, int, unsigned);
char* fn_80191044(char*, char*, int);
}
extern "C" void fn_802806DC(O* o, P* p) {
    int two = 2;
    memset(o, 0, 0xb0);
    memset(p, 0, 0x40);
    int z = 0;
    o->p94 = p;
    o->b1 = 0x20;
    o->i78 = z;
    float one = lbl_80383790[0];
    o->m[0] = one;
    float zf = lbl_80383794[0];
    o->m[15] = one;
    o->m[14] = zf;
    o->m[1] = zf; o->m[2] = zf; o->m[3] = zf; o->m[4] = zf;
    o->m[5] = one;
    o->m[6] = zf; o->m[7] = zf; o->m[8] = zf; o->m[9] = zf;
    o->m[10] = one;
    o->m[11] = zf; o->m[12] = zf; o->m[13] = zf;
    o->h2 = z;
    o->p94->w0 = z;
    int off = 0;
    do {
        *(S32*)((char*)o->p94 + 4 + off) = 0;
        off += 4;
    } while (--two);
    o->f8c = lbl_80383790[0];
    fn_80191044(o->p94->name, lbl_80383780, 0x14);
    o->p94->i14 = two;
    o->p94->i18 = two;
    o->v50[0] = zf; o->v50[2] = zf; o->v50[1] = zf;
    o->f5c = zf;
    o->v60[0] = zf; o->v60[2] = zf; o->v60[1] = zf;
    o->v6c[0] = zf; o->v6c[2] = zf; o->v6c[1] = zf;
    o->i90 = two;
}
