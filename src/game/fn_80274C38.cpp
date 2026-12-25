#include "port/types.h"
struct Rec { U16 id, id2; GP(char) base; S32 used; S32 xc; S32 flags; };   // flags bit 31: active
extern "C" {
void ParticleMgr__KillGroupEmitters(unsigned short, int);
void WindMgr__FreeGroup(unsigned short);
char* Database__FindObjectByType(Rec*, unsigned short, char*, int, U16*, GP(char)*, S32*, S32*);   // first entry
char* fn_80273668(void);                 // next entry
void fn_80274D00(char*, unsigned short); // unload entry
int MemFree(void*);                 // free
void Database__UnloadType(Rec*);                  // remove record's group
}
// Unload a file record (an active one only when forced); 0 when refused.
extern "C" int fn_80274C38(Rec* r, int force)
{
    if (!r) return 1;
    if (r->flags < 0 && !force) return 0;
    ParticleMgr__KillGroupEmitters(r->id2, 0);
    WindMgr__FreeGroup(r->id);
    unsigned short kind;
    for (char* e = Database__FindObjectByType(r, 0xfffe, 0, 0, &kind, 0, 0, 0); e; e = fn_80273668())
        fn_80274D00(e, kind);
    if (r->base) {
        MemFree(r->base);
        r->base = 0;
    }
    Database__UnloadType(r);
    MemFree(r);
    return 1;
}
