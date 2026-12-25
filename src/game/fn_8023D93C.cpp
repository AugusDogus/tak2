#include "port/types.h"
struct Rec { char pad[0xd0]; char d0[1]; };
struct Owner {
    char pad[0x34];
    F32 v34[3];
    F32 v40[3];
    char pad4c[0x18];
    F32 v64[3];
    char pad70[0x10];
    GP(Rec) rec;
};
struct Emitter { GP(Owner) owner; S32 handle; S32 c8; GP(char) table; };
extern "C" {
extern char CActorSoundEmitter__vtable[];
extern S32 gSound;
int fn_8025D2BC(int g, void* p, int);
void fn_802640E4(int h, void* a, void* b);
void fn_80264104(int h, void* a);
}
// Constructor: table pointer, owner and a handle created from the owner's record; configures it from the owner's vectors.
extern "C" Emitter* fn_8023D93C(Emitter* o, Owner* p, int pa5)
{
    o->table = CActorSoundEmitter__vtable;
    o->c8 = 0;
    o->owner = p;
    o->handle = fn_8025D2BC(gSound, p->rec->d0, pa5);
    fn_802640E4(o->handle, o->owner->v40, o->owner->v34);
    fn_80264104(o->handle, o->owner->v64);
    return o;
}
