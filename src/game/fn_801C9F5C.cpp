#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80405788;
float fn_801CA0F4(float x);
int fn_8026022C(char* p, void* a);
}
// As fn_801C9E8C (same object); the spawn here goes through slot 4 and returns its result.
struct Spawner {
    S32 id; F32 rate; S32 made; S32 fc; char pad[8];
    VS1(a) virtual int Prep(void* ctx, int flag);
    virtual void Done(void* ctx);
    virtual void* Make(void* at, int id, float k, float r);
    virtual int MakeAt(void* at, float k, float r);
};
extern "C" int fn_801C9F5C(Spawner* o, void* a1, void* a2, float x)
{
    if (!o->Prep(a2, 1)) return 0;
    if (!fn_8026022C((char*)lbl_80405788 + 0xcc, a1)) return 0;
    o->Done(a2);
    return o->MakeAt(a1, fn_801CA0F4(x), o->rate);
}
