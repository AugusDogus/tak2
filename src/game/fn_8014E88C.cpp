#include "port/types.h"
#include "game/vtab.h"
struct State { char pad[4]; VS5(a) virtual void Enter(); virtual void Leave(); };
struct Rider {
    char p0[0xb0];
    GP(State) cur;
    GP(State) next;
    char walk[0x25c];
    char ride[0x29c];
    S32 f5b0;
    char p5b4[8];
    S32 f5bc;
};
// Picks the wanted state and switches to it if it is not the current one.
extern "C" State* fn_8014E88C(Rider* p)
{
    if (!p->f5b0 || p->f5bc) p->next = (State*)p->ride;
    else p->next = (State*)p->walk;
    if (p->next != p->cur) {
        p->cur->Leave();
        p->next->Enter();
        p->cur = p->next;
    }
    return p->cur;
}
