#include "port/types.h"
extern "C" { int strlen(const char* s); void* MemAlloc(int n, int a); char* strcpy(char* d, const char* s); }
struct T { char pad[0x14]; U32 n14; };
struct O { char pad[0x1c]; GP(T) p1c; char pad2[8]; GP(F32) p28; GP(unsigned char) p2c; char pad3[0xc]; S32 c3c; S32 c40; };
extern "C" void fn_802A6344(O* o, char* s) {
    if (o->p1c->n14 && o->c40) {
        char* p = s + (o->c3c + 0x34);
        for (unsigned i = 0; i < o->p1c->n14; i++) {
            if (o->p2c[i] == 5) {
                int n = strlen(p) + 1;
                GP(char) q = (char*)MemAlloc(n, 8);
                strcpy(q, p);
                p += n;
                o->p28[i] = *(F32*)&q;   // the variable array is F32, a string is stored through it
            }
        }
    }
}
