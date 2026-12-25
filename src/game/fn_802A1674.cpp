#include "port/types.h"
struct N {
    char pad[4];
    GP(N) next;
    U16 flags;
    char pad2[0x44 - 0xa];
    GP(void) p44;
    char pad3[0x4c - 0x48];
    char sub[0x80 - 0x4c];
    GP(F32) p80;
};
struct G { char pad[0xc]; GP(N) head; };
extern "C" {
extern G lbl_803D7078;
extern char lbl_803D5F38[];
extern char lbl_803D5FB8[];
extern const F32 lbl_80384038[];
void fn_8028D338(int);
void RenderState__Change(int, int);
void fn_802B1D28(int);
char* fn_8029ACA4(void);
int fn_80271F88(char*, void*, int);
void fn_802BE39C(void*, char*, char*, char*, int);
void fn_8028D378(int);
void fn_802B1D44(int);
}
extern "C" int SwooshStreak__RenderAll(void) {
    G* g = &lbl_803D7078;
    if (g->head) {
        fn_8028D338(0);
        RenderState__Change(6, 0);
        fn_802B1D28(6);
        N* n = g->head;
        while (n) {
            N* c = n;
            n = n->next;
            if ((c->flags & 0xc) == 0xc) {
                if (!c->p80 || *c->p80 != lbl_80384038[0]) {
                    if (fn_80271F88(fn_8029ACA4() + 0x8c, c->sub, 0))
                        fn_802BE39C(c->p44, lbl_803D5F38, lbl_803D5FB8, lbl_803D5F38, 0);
                }
            }
        }
        fn_8028D378(0);
        fn_802B1D44(6);
    }
}
