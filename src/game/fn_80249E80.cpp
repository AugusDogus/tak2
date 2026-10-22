#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct V3 { F32 x, y, z; };
struct Se { char pad[0x28]; V3 v28; char pad2[0x34 - 0x34]; };
struct Re { char pad[0x18]; V3 v18; V3 v24; V3 v30; V3 v3c; char pad2[0x6c - 0x48]; };
struct P0 { char pad[0x34]; S32 p34; };
struct O {
    char pad[8];
    S32 n8;
    GP(char) p0c;
    char pad2[0x3c - 0x10];
    GP(char) p3c;
    char pad3[0x6c - 0x40];
    F32 f6c;
    S32 i70;
};
extern "C" {
extern F32 lbl_803809C4[];
int fn_802AD408(int);
void fn_8023ED30(O*);
void fn_8023F760(O*);
}
extern "C" void fn_80249E80(O* o) {
    if (fn_802AD408(*(S32*)(o->p0c + 0x34))) {
        fn_8023ED30(o);
        float k = lbl_803809C4[0];
        *(V3*)(o->p3c + 0x18) = *(V3*)(o->p0c + 0x28);
        V3* z = (V3*)(o->p3c + 0x24);
        z->x = k; z->z = k; z->y = k;
        for (int i = 1; i < o->n8; i++) {
            char* r = o->p3c + i * 0x6c;
            *(V3*)(r + 0x18) = *(V3*)(o->p0c + i * 0x34 + 0x28);
            V3* q = (V3*)(o->p3c + i * 0x6c + 0x24);
            q->x = k; q->z = k; q->y = k;
            r = o->p3c + i * 0x6c;
            *(V3*)(r + 0x3c) = *(V3*)(r + 0x18);
            r = o->p3c + i * 0x6c;
            *(V3*)(r + 0x30) = *(V3*)(r + 0x3c);
        }
        o->i70 = 0;
        o->f6c = lbl_803809C4[0];
        fn_8023F760(o);
    }
}
