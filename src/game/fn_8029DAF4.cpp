#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=5,a2=8 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=5,a2=7 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=5,a2=9 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=5,a2=10 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=6,a2=8 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { extern GP(char) lbl_803D6D1C; void fn_8029E934(void* s, int i); void* memcpy(void*, const void*, ...); }
struct S { char pad[8]; S32 k[1]; };
extern "C" void fn_8029DAF4(unsigned id, int key) {
    char* s = lbl_803D6D1C + (id >> 16) * 0x98;
    if (*(U32*)(s + 0x90) == id) {
        int n = *(S32*)(s + 0x18);
        int i = 0;
        S32* k = (S32*)(s + 8);
        if (i < n) {
            if (k[0] != key) {
                do { i++; if (i >= n) break; } while (k[i] != key);
            }
        }
        if (i != n) {
            fn_8029E934(s, i);
            int m = *(S32*)(s + 0x18);
            if (i < m - 1) memcpy(s + 8 + i * 4, s + 0xc + i * 4, (m - (i + 1)) * 4);
            *(S32*)(s + 0x18) = *(S32*)(s + 0x18) - 1;
        }
    }
}
