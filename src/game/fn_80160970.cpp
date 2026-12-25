#include "port/types.h"
struct Owner;
typedef void (Owner::*Handler)();
struct Functor { S32 pad; GP(char) vt; GP(Owner) owner; Handler fn; void Set(Owner* o, Handler f) { owner = o; fn = f; } };
struct Avatar { char pad[0x3f8]; GP(Functor) hook; char pad2[0x6110 - 0x3fc]; S32 counts[15]; };
struct Owner { GP(Avatar) avatar; char pad[0x1bc]; Functor hook; char pad2[0x200 - 0x1d4]; S32 n, m; void OnHook() asm("fn_80161934"); };
extern "C" void fn_80160970(Owner* o) {
    char* p = (char*)o;
    char* b = p + 8;
    PORT_F(GP(char), b, 0x30) = p + 0x180;
    PORT_F(GP(char), b, 0x34) = p + 0x170;
    PORT_F(GP(char), b, 0x40) = p + 0x1b0;
    PORT_F(GP(char), b, 0xe4) = p + 0x120;
    o->hook.Set(o, &Owner::OnHook);
    o->avatar->hook = &o->hook;
    o->m = 0;
    for (int i = 0; i < 15; i++) o->avatar->counts[i] = 0;
    o->n = 0;
}
