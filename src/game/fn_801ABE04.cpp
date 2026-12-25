#include "port/types.h"
struct P { 
    virtual void s0();
    virtual int A();
};
struct O { GP(P) p; };
extern "C" {
void GameApp__EndCurrentLoop(void*);
}
extern "C" int GameApp__SetCurrentLoop(O* o, P* p)
{
    GameApp__EndCurrentLoop(o);
    o->p = p;
    if (p) return p->A();
    return 1;
}
