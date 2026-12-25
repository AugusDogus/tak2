#include "port/types.h"
#include "game/vtab.h"
extern "C" { int fn_802C497C(void* p); char* fn_802C4FD4(void* o, int i); int fn_802C4FC8(void* o); }
struct W {
    char d[0x60];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS3(f3)
    virtual void s27();
    virtual void s28(int a);
    virtual void s29();
};
struct O { char pad[0x20]; GP(W) w; char pad2[0x8c]; GP(void) pb0; char pad3[0xc]; S32 cc0; };
extern "C" int SfxEnvPlayer__BuildTriggerTree(O* o) {
    if (o->pb0) fn_802C497C(o->pb0);
    o->w->s27();
    o->w->s28(*(S32*)((char*)o + 0xc0));
    if (o->pb0) {
        int i = 0;
        while (i < fn_802C4FC8(o->pb0)) {
            char* e = fn_802C4FD4(o->pb0, i);
            i++;
            o->w->s28(*(S32*)(e + 0x64));
        }
    }
    o->w->s29();
    return 1;
}
