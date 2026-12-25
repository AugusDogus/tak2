#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; };
extern "C" {
extern GP(N) lbl_803D6710[];
extern char lbl_803D6704[];
extern char gParticleSystem[];
int fn_80295820(void* n);
void fn_801BBAB8(void* l, int a);
void SList__LinkArray(void* l, int a, int b, int c);
}
extern "C" void ParticleMgr__FlushSpawnRequests(void)
{
    N* n = lbl_803D6710[0];
    if (n) do {
        fn_80295820(n);
        n = n->next;
    } while (n);
    fn_801BBAB8(lbl_803D6704, 0);
    char* g = gParticleSystem;
    SList__LinkArray(lbl_803D6704, PORT_F(S32, g, 0x44c), PORT_F(S32, g, 8), 0x70);
    fn_801BBAB8(g + 0x45c, 0);
}
