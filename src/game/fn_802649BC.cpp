#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80264C58(void* o, int a);
int fn_8026900C(void* l, void* e);
}
struct Pv { char d[0x60]; VS8(a) virtual int Get(); };   // vptr at +0x60, slot 8
// Resolves the entry and, when registered, invokes its member callback (record at +0x28 of the object at +0x54) with the provider's value; returns whether it did.
extern "C" int fn_802649BC(char* o, int a)
{
    char* e = fn_80264C58(o, a);
    if (e && fn_8026900C(PORT_F(char*, o, 0x24), e)) {
        Pv* p = PORT_F(Pv*, o, 0x20);
        char* rec = PORT_F(char*, e, 0x54);
        short d = PORT_F(S16, rec, 0x28);
        char* r = rec + 0x28;
        char* self = e + d;
        int v = p->Get();
        ((void (*)(void*, int))PORT_F(void*, r, 4))(self, v);
        return 1;
    }
    return 0;
}
