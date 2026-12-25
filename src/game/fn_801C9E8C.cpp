#include "port/types.h"
#include "game/vtab.h"
extern "C" float fn_801CA0F4(float x);
// Object with vptr at +0x18: slot 1 prepares (arg, flag), slot 2 finishes, slot 3 creates, slot 4 creates from a point.
struct Spawner {
    S32 id; F32 rate; S32 made; S32 fc; char pad[8];
    VS1(a) virtual int Prep(void* ctx, int flag);
    virtual void Done(void* ctx);
    virtual void* Make(void* at, int id, float k, float r);
    virtual int MakeAt(void* at, float k, float r);
};
// Spawn one object scaled by x for context a1/a2; stores it at +8. Returns 1 on success.
extern "C" int AvatarVoice__Say(Spawner* o, void* a1, void* a2, float x)
{
    if (o->Prep(a2, 0)) {
        int id = o->id;
        void* m = o->Make(a1, id, fn_801CA0F4(x), o->rate);
        if (m) {
            o->Done(a2);
            o->made = (int)m;
            return 1;
        }
    }
    return 0;
}
