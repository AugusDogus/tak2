#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802323FC(void*);
}
static inline void Rel(char* x)
{
    char* c = F(char*, x, 0);
    if (c && F(int, x, 0xc)) {
        if (F(int, x, 0xc) == F(int, c, 0x18)) {
            int g = (F(int, x, 0xc) & 0x7fffffff) + 1;
            F(int, c, 0x18) = g;
            if (g < 0)
                F(int, c, 0x18) = 0;
        }
    }
    F(int, x, 0xc) = 0;
}
static inline char* Next(char* x, int key)
{
    if (F(int, x, 0x10) != F(int, x, 4)) {
        do {
            int d = F(int, x, 0x10);
            int n = F(int, x, 4);
            int cnt = F(int, F(char*, x, 8) + (n - d) * 8, -4);
            if (F(int, x, 0x14) == cnt) {
                F(int, x, 0x10) = d + 1;
                if (d + 1 == n) {
                    Rel(x);
                    return 0;
                }
                F(int, x, 0x14) = 0;
            }
            int d2 = F(int, x, 0x10);
            int n2 = F(int, x, 4);
            int pos = F(int, x, 0x14);
            char* arr = F(char*, F(char*, x, 8), (n2 - d2) * 8 - 8);
            char* e = *(GP(char)*)(arr + pos * 4);
            F(int, x, 0x14) = pos + 1;
            if (F(int, e, 0) != key) {
                F(int, e, 0) = key;
                return e;
            }
        } while (F(int, x, 0x10) != F(int, x, 4));
    }
    Rel(x);
    return 0;
}
extern "C" char* fn_80232068(char* o, int key)
{
    char* x = o + 0x774;
    char* e = Next(x, key);
    if (e)
        return e;
    for (;;) {
        int stop = 0;
        if (F(int, o, 0x5c) != 0) {
            char* ent = o + 0x70 + F(int, o + 0x70, 0x700) * 0x38;
            float dx = F(float, o, 0x60) - F(float, ent, 0x28);
            float dy = F(float, o, 0x64) - F(float, ent, 0x2c);
            float dz = F(float, o, 0x68) - F(float, ent, 0x30);
            float r = F(float, ent, 0x34);
            float ax = __builtin_fabs(dx), ay = __builtin_fabs(dy), az = __builtin_fabs(dz);
            int in = 0;
            if (!(ax > r))
                if (!(ay > r))
                    in = az <= r;
            if (in)
                stop = 1;
        }
        if (stop || F(int, o, 0x6c) != 0)
            return 0;
        fn_802323FC(o);
        e = Next(x, key);
        if (e)
            return e;
    }
}
