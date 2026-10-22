#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0,a2=0 PPC_POKE=0x803D6200=0x92000000,0x92000000=0,0x92000038=0x00040000,0x9200004c=0x92100000
// ppcdiff-run: PPC_ARGS=a1=0,a2=1 PPC_POKE=0x803D6200=0x92000000,0x92000000=0,0x92000038=0x00140000,0x9200004c=0x92100000
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_803D6200;
extern const F32 lbl_80383998[], lbl_8038399C[];
void fn_8000FBA0(void*, void*);  // out a1=16
void fn_80275DD0(void*);
void fn_80275DE0(void*);
void fn_802935D0(void*);
void fn_80293654(void*);
void fn_8028A978(void*, int);
}
extern "C" void fn_8028741C(unsigned id, int flag)
{
    char* s = lbl_803D6200 + (id >> 16) * 0x50;
    if (F(unsigned, s, 0) != id)
        return;
    unsigned v = F(unsigned short, s, 0x38);
    int cur = ((v ^ 0x10) >> 4) & 1;
    if (flag == cur)
        return;
    unsigned nv;
    if (flag != 0)
        nv = v & 0xffef;
    else
        nv = v | 0x10;
    F(unsigned short, s, 0x38) = nv;
    unsigned kind = F(unsigned short, s, 0x38) & 0xf;
    if (kind == 2) {
        if (flag == 0) {
            fn_80293654(F(void*, s, 0x4c));
            return;
        }
        F32* E = F(F32*, s, 0x34);
        F32* M = (F32*)(F(char*, F(char*, s, 8), 0x80) + 0x10);
        float C[16];
        float z = lbl_80383998[0];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++)
                C[i * 4 + j] = E[i * 4] * M[j] + E[i * 4 + 1] * M[4 + j] + E[i * 4 + 2] * M[8 + j];
            C[i * 4 + 3] = z;
        }
        for (int j = 0; j < 3; j++)
            C[12 + j] = E[12] * M[j] + E[13] * M[4 + j] + E[14] * M[8 + j] + M[12 + j];
        C[15] = lbl_8038399C[0];
        float D[16];
        fn_8000FBA0(D, C);
        Vec3f p = F(Vec3f, s, 0x1c);
        Vec3f r(p.x * D[0] + p.y * D[4] + p.z * D[8] + D[12],
                p.x * D[1] + p.y * D[5] + p.z * D[9] + D[13],
                p.x * D[2] + p.y * D[6] + p.z * D[10] + D[14]);
        F(Vec3f, s, 0x10) = r;
        fn_802935D0(F(void*, s, 0x4c));
    } else if (kind == 1) {
        if (flag != 0)
            fn_80275DD0(F(char*, s, 0x4c) + 8);
        else
            fn_80275DE0(F(char*, s, 0x4c) + 8);
    } else if (kind == 4)
        fn_8028A978(F(void*, s, 0x4c), flag);   // flag passes through r4
}
