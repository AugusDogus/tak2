#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void Kill(int); };
extern "C" {
extern S32 kLayerNone;
void CActor_MarkForDeath(void*, float);
void fn_8007F834(char*);
}
// Remove the object once: kill it, fade it out, also fade out an idle carrier, reset flags, stop its sound (owns its literal).
extern "C" void fn_8007FA3C(char* o)
{
    if (F(int, o, 0x44c)) return;
    F(int, o, 0x44c) = 1;
    ((Obj*)o)->Kill(1);
    CActor_MarkForDeath(o, 0.0f);
    if (F(char*, o, 0x3c4)) {
        char* att = F(char*, o, 0x3c4);
        int dead = 0;
        if (F(int, att, 0x8c) && F(int, att, 0x90) <= 0) dead = 1;
        if (!dead && F(float, F(char*, o, 0x3c4), 0x114) == 0.0f) CActor_MarkForDeath(F(char*, o, 0x3c4), 0.0f);
        F(char*, o, 0x3c4) = 0;
    }
    F(int, o, 0x14) = kLayerNone;
    fn_8007F834(o);
}
