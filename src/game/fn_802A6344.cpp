#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x1c=0x91100000,0x91100014=4,a1+0x40=1,a1+0x2c=0x91110000,0x91110000=0x05050505,a1+0x28=0x91120000 PPC_RET=fn_801BA0CC=0x91130000
extern "C" { int fn_80190E70(const char* s); void* fn_801BA0CC(int n, int a); char* fn_80190DEC(char* d, const char* s); }
struct T { char pad[0x14]; U32 n14; };
struct O { char pad[0x1c]; GP(T) p1c; char pad2[8]; GP(GP(char)) p28; GP(unsigned char) p2c; char pad3[0xc]; S32 c3c; S32 c40; };
extern "C" void fn_802A6344(O* o, char* s) {
    if (o->p1c->n14) {
        if (o->c40) {
            unsigned i = 0;
            char* p = s + (o->c3c + 0x34);
            int off = 0;
            if (i < o->p1c->n14) {
                do {
                    if (o->p2c[i] == 5) {
                        int n = fn_80190E70(p) + 1;
                        char* q = (char*)fn_801BA0CC(n, 8);
                        char* r = q;
                        fn_80190DEC(r, p);
                        p += n;
                        *(GP(char)*)((char*)o->p28 + off) = r;
                    }
                    i++;
                    off += 4;
                } while (i < o->p1c->n14);
            }
        }
    }
}
