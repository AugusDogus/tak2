#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Nd { GP(Nd) next; char pad[0xc]; S32 f10; char pad2[2]; U16 h; char pad3[1]; unsigned char fl; };
struct St { char pad[0x35c]; S32 a, b, c, d, e, f; };
struct Gl { char pad[0x3c]; GP(St) s; };
struct W { char pad[1]; unsigned char b; };
extern "C" {
extern Gl lbl_803D6A08;
extern GP(St) lbl_803D6A44[];
extern GP(W) lbl_804057E4;
void fn_802BA2C4(int);
void fn_802B973C(void* m);   // load a 4x4 matrix
void fn_8031FD50(int, int, int);
void fn_8032013C(void);
void fn_802B1920(int, int);
void fn_80323820(void*, int);
}
// a = the 4x4 matrix to load (the caller passes its current matrix; was int, PORT proto_asm 2026-10-06)
extern "C" void fn_802B557C(char* o, void* a)
{
    fn_802BA2C4(1);
    fn_802B973C(a);
    fn_8031FD50(9, F(int, o, 0x54), 0xc);
    fn_8031FD50(0xd, F(int, o, 0x90), 8);
    fn_8032013C();
    Nd* n = F(Nd*, o, 0x78);
    if (n) {
        do {
            if (n->fl & 0x20) {
                int k = 1;
                if (n->fl & 2)
                    k = 2;
                fn_802B1920(2, k);
                fn_80323820((char*)n + 0x20, n->f10);
                Gl* g = &lbl_803D6A08;
                if (g->s) {
                    g->s->a = g->s->a + n->h;
                    W* w = lbl_804057E4;
                    if (w->b & 4)
                        lbl_803D6A08.s->b = lbl_803D6A08.s->b + n->h;
                    else
                        lbl_803D6A08.s->c = lbl_803D6A08.s->c + n->h;
                    if (lbl_803D6A08.s)
                        lbl_803D6A08.s->e = lbl_803D6A08.s->e + n->h;
                }
            }
            n = n->next;
        } while (n);
    }
    St* s = lbl_803D6A44[0];
    if (s)
        s->d = s->d + F(int, o, 0x74);
}
