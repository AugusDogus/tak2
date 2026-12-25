#include "port/types.h"
struct D { char pad[0x18]; S16 s18; char pad2[0x54 - 0x1a]; U32 f54; };
struct P { char pad[4]; U32 fl; char pad1[4]; GP(D) d; char pad2[0xa8 - 0x10]; U16 h; char pad3[0xc4 - 0xaa]; GP(P) next; };
struct Lst { GP(P) head; S32 a, b, c; };
extern "C" {
extern char gParticleSystem[];
void ParticleMgr__BindTexture(int);
void fn_8028E6C8(int, int);
void fn_8028D338(int);
void RenderState__Change(int, int);
int fn_80295FF8(P*, unsigned, S32*, int);
void ParticleMgr__DrawIndexedQuads(int, int);
int fn_80297F04(S32*);
void fn_8028D378(int);
}
static inline char* Inline1(char* a, const int& b) { return a + b; }
static inline char* Inline3(char* a, const int& b) { return a + b; }
static inline char* Inline2(char* a, int b) { return Inline3(a, b); }
extern "C" int fn_8028E4C4(int idx, int arg, S32* cnt)
{
    Lst* l = (Lst*)(Inline2(gParticleSystem, 0x20) + idx * 16);
    if (l->head) {
        ParticleMgr__BindTexture(0);
        fn_8028E6C8(idx, arg);
        fn_8028D338(idx);
        P* n = l->head;
        if (n) {
            do {
                P* p = n;
                while (p && (p->fl & 0x400))
                    p = p->next;
                if (!p)
                    break;
                D* d = p->d;
                n = p->next;
                unsigned f = d->f54;
                int sum = 0;
                int s18 = d->s18;
                int base = *cnt; unsigned key = f & 0x18c00;
                
                unsigned h = p->h;
                if (f & 0x400)
                    RenderState__Change(6, 1);
                else
                    RenderState__Change(6, 0);
                RenderState__Change(0x13, (key & 0x8000) ? 0x60 : 0);
                RenderState__Change(3, (key & 0x10000) ? 8 : 1);
                P* q = p;
                if (n != 0 || 1) {
                    while (p) {
                        if (!(p->fl & 0x400) && p->h == h && p->d->s18 == s18 && (p->d->f54 & 0x18c00) == key) {
                            p->fl |= 0x400;
                            *(S32*)(Inline1(gParticleSystem, 0x604)) = *(S32*)(gParticleSystem + 0x604) + 1;
                            sum += fn_80295FF8(p, key, cnt, (p->d->f54 >> 21) & 1);
                        }
                        p = p->next;
                        int t1 = (unsigned)(sum + base) > 199; if (t1)
                            p = 0;
                    }
                }
                ParticleMgr__BindTexture(h);
                ParticleMgr__DrawIndexedQuads(base, sum * 4);
                if ((unsigned)(sum + base) > 199)
                    fn_80297F04(cnt);
            } while (n);
        }
        fn_8028D378(idx);
    }
}
