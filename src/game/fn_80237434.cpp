#include "port/types.h"
extern "C" {
int fn_80236DB8(void* o);
int fn_80237184(void* o);
void fn_801BDA74(void* a, void* b, int v);
}
// For each index pair of the table (+0x14) calls fn_801BDA74 with the two 0x18-byte records of the table at +0x10.
extern "C" void fn_80237434(char* o, int v)
{
    if (fn_80236DB8(o)) {
        if (fn_80237184(o)) {
            int n = PORT_F(S32, PORT_F(char*, o, 0x14), 0x18);
            if (n > 0) {
                int cnt = n;
                int off = 0;
                do {
                    char* t = PORT_F(char*, PORT_F(char*, o, 0x14), 0x20);
                    char* base = PORT_F(char*, PORT_F(char*, o, 0x10), 0x20);
                    char* e = t + off;
                    int i = PORT_F(S32, t, off);
                    int j = PORT_F(S32, e, 4);
                    off += 8;
                    fn_801BDA74(base + i * 0x18, base + j * 0x18, v);
                } while (--cnt);
            }
        }
    }
}
