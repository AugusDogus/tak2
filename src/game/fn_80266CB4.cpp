#include "port/types.h"
#include "game/vtab.h"
struct Actor { char pad[0x20]; S32 f20; S32 f24; VS2(a) virtual void Leave(); };
struct Zone {
    S32 id;
    VS4(b) virtual int Enabled();
    int Id() const { return id; }
};
struct Area : Actor, Zone {
    int On() const { return f20 != 0; }
};
struct Hits {
    GP(GP(Zone)) data; S32 count;
    Area* At(int i) const { return (Area*)(Zone*)data[i]; }
    Area* Get(int i) const { return (Area*)(i < count ? (Zone*)data[i] : 0); }
};
struct Contacts { Hits a, b; GP(Hits) now; GP(Hits) old; S32 max; };
struct Mgr { char pad[0x17c]; GP(void) tree; };
extern "C" {
int fn_802C4FC8(void*);
int fn_802C5024(void*);
void SfxEnvPlayer__AllocSourceLists(Mgr*, Contacts*, int);
int fn_802C502C(void*, void*, GP(Zone)*, int, int);
int EnvSoundSource__CheckTriggerTime(Area*, void*);
void EnvSoundSource__Start(Area*, Mgr*, void*);
void fn_80267088(Mgr*, Contacts*);
}
// Updates the areas around pos: leaves those no longer touched, enters or refreshes the others. Both hit lists are sorted by id.
extern "C" void fn_80266CB4(Mgr* o, void* pos, Contacts* c, void* who)
{
    if (!o->tree || !fn_802C4FC8(o->tree)) return;
    int j = 1;
    SfxEnvPlayer__AllocSourceLists(o, c, fn_802C5024(o->tree));
    c->now->count = fn_802C502C(o->tree, pos, c->now->data, c->max, 1);
    Area* old = c->old->Get(0);
    for (int i = 0; i < c->now->count; i++) {
        Area* a = c->now->At(i);
        while (old && old->Id() < a->Id()) {
            old->Leave();
            old = c->old->Get(j++);
        }
        int in = EnvSoundSource__CheckTriggerTime(a, who);
        int on = a->On();
        if (!a->Enabled()) a->Leave();
        else if (in && !on) EnvSoundSource__Start(a, o, who);
        if (old && old->Id() == a->Id()) old = c->old->Get(j++);
    }
    while (old) {
        old->Leave();
        old = c->old->Get(j++);
    }
    fn_80267088(o, c);
}
