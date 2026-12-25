#include "port/types.h"
struct P { char pad[0x14]; U32 n14; };

struct X {
    char pad[0x1c];
    GP(P) p1c;
    GP(void) p20;
    char pad2[4];
    GP(F32) v28;
    GP(unsigned char) ty;
    GP(void) p30;
    char pad3[4];
    GP(void) p38;
};
struct O { char pad[0xf0]; GP(X) e[4]; };
extern "C" {
int MemFree(void*);
void Heap_DeleteArray(void*);
}
extern "C" void fn_802A57D4(O* o, int idx) {
    X* x = o->e[idx];
    if (x->v28) {
        for (unsigned i = 0; i < x->p1c->n14; i++) {
            if (x->ty[i] == 5) MemFree(*(GP(char)*)&x->v28[i]);
        }
    }
    if (x) {
        void* z = x->p20;
        if (z) {
            Heap_DeleteArray(z);
            x->p20 = 0;
        } else {
            F32* a = x->v28;
            if (a) {
                Heap_DeleteArray(a);
                x->v28 = (F32*)z;
            } else {
                unsigned char* b = x->ty;
                if (b) {
                    Heap_DeleteArray(b);
                    x->ty = (unsigned char*)a;
                } else {
                    void* c = x->p30;
                    if (c) {
                        Heap_DeleteArray(c);
                        x->p30 = b;
                    } else {
                        void* d = x->p38;
                        if (d) {
                            Heap_DeleteArray(d);
                            x->p38 = c;
                        }
                    }
                }
            }
        }
        MemFree(x);
    }
    o->e[idx] = 0;
}
