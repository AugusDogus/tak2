#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a3=2
struct P { char pad[0x14]; U32 n14; char pad2[0x38 - 0x18]; S32 f38; };
struct X {
    char pad[8];
    signed char b8;
    char pad1[0x1c - 9];
    GP(P) p1c;
    char pad2[0x28 - 0x20];
    GP(S32) v28;
    GP(unsigned char) ty;
    GP(F32) st;
};
struct XX { char pad[0x28]; GP(S32) v28; GP(unsigned char) ty; GP(F32) st; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802ABD80(X*, int);
int fn_80190E70(char*);
void* fn_801BA0CC(int, int);
void fn_80190DEC(void*, char*);
}
extern "C" int fn_802A8BE0(char* o, int idx, GP(S32)* cnt) {
    X* x = F(X*, o + 0xf0, idx * 4);
    if (x && x->p1c->f38) *cnt = *cnt + 1;
    S32* pc = *cnt;
    int slot = *pc;
    *cnt = pc + 1;
    fn_802ABD80(x, slot);
    signed char top = x->b8;
    x->b8 = top - 1;
    ((F32*)x->v28)[slot] = x->st[top];
    if (x->ty[slot] == 5) {
        P* r = x->p1c;
        for (unsigned i = 0; i < r->n14; i++) {
            if ((int)i != slot && x->ty[i] == 5 && x->v28[i] == x->v28[slot]) {
                char* s = (char*)x->v28[i];
                char* buf = (char*)fn_801BA0CC(fn_80190E70(s) + 1, 8);
                fn_80190DEC(buf, s);
                x->v28[slot] = (int)buf;
                break;
            }
        }
    }
    return 0;
}
