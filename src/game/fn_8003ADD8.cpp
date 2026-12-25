#include "port/types.h"
struct Rec { char pad[0x130]; U32 flags; char pad2[0xec]; };
struct Mgr { char pad[0xfc]; GP(Rec) rec[5]; };
extern "C" {
void* fn_80033B20(void*);               // record constructor (0x220 bytes)
void fn_80033BBC(Rec*, int);           // reset record
}
static inline bool IsFree(Rec* r) {
    bool b = true;
    if (!(r->flags & 0x200)) b = false;
    return b;
}

// Take a free command record from the pool of five (reset, keeping its buffer), or allocate
// a new one.
extern "C" Rec* fn_8003ADD8(Mgr* p) {
    int i;
    for (i = 0; i < 5; i++)
        if (IsFree(p->rec[i])) break;
    if (i != 5) {
        p->rec[i]->flags &= ~0x200;
        fn_80033BBC(p->rec[i], 0);
        return p->rec[i];
    }
    return (Rec*)fn_80033B20(::operator new(0x220));
}
