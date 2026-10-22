#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802318BC(void*, F32*, int, void*);
static inline void Release(char* o)
{
    char* c = F(char*, o, 0x18);
    if (c && F(int, o, 0x24)) {
        if (F(int, o, 0x24) == F(int, c, 0x18)) {
            int g = (F(int, o, 0x24) & 0x7fffffff) + 1;
            F(int, c, 0x18) = g;
            if (g < 0)
                F(int, c, 0x18) = 0;
        }
    }
}
extern "C" int fn_8023165C(char* o, char* t, char* h)
{
    int ctr = F(int, t, 0x1c) + 1;
    F(int, t, 0x1c) = ctr;
    if (ctr == 0) {
        for (int i = 0; i < F(int, t, 0x24); i++)
            F(int, F(char*, t, 0x20), i * 0x24) = 0;
        F(int, t, 0x1c) = 1;
    }
    Release(o);
    F(char*, o, 0x18) = h;
    F(int, o, 0x24) = 0;
    int g2 = F(int, h, 0x18);
    if (g2 >= 0) {
        g2 = g2 | 0x80000000;
        F(int, h, 0x18) = g2;
        F(int, o, 0x24) = g2;
    } else
        F(int, o, 0x24) = 0;
    char* c2 = F(char*, o, 0x18);
    F(int, o, 0x1c) = 0;
    if (F(int, o, 0x24) == F(int, c2, 0x18))
        F(int, c2, 0x14) = F(int, c2, 8);
    F(int, o, 0x2c) = 0;
    F(int, o, 0x28) = 0;
    char* S = F(char*, t, 4);
    float sv[4];
    sv[0] = F(float, S, 0x1c);
    sv[1] = F(float, S, 0x20);
    sv[2] = F(float, S, 0x24);
    sv[3] = F(float, S, 0x28);
    float r = sv[3];
    int in = 0;
    if (!(F(float, o, 0xc) < sv[0] - r))
        if (!(F(float, o, 0) > sv[0] + r))
            if (!(F(float, o, 0x10) < sv[1] - r))
                if (!(F(float, o, 4) > sv[1] + r))
                    if (!(F(float, o, 0x14) < sv[2] - r))
                        in = F(float, o, 8) <= sv[2] + r;
    if (in)
        fn_802318BC(o, sv, F(int, t, 0x18), o);
    if (F(int, o, 0x1c) == 0) {
        Release(o);
        F(int, o, 0x24) = 0;
        return 0;
    }
    return 1;
}
