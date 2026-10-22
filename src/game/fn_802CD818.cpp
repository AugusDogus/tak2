#include "port/types.h"
extern "C" void fn_802D1F1C(void* p);
struct Cv { virtual void v0(void* a); };
struct O { char pad[0x1a0]; char b[0x164]; GP(void) p304; };
extern "C" void fn_802CD818(char* o, int a, Cv* c) {
    if (a) c->v0(o + 0x1a0);
    else fn_802D1F1C(*(GP(void)*)(o + 0x304));
}
