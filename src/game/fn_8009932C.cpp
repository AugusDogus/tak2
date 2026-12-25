// ppcdiff-run: --sane PPC_POKE=a1+0xc8=0
// ppcdiff-run: --sane PPC_RET=fn_802AB73C=0x92000000 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: --sane PPC_RET=fn_802AB73C=0x92000000 PPC_AFTER=fn_802AB73C:a3+0=0
// ppcdiff-run: --sane PPC_RET=fn_802AB73C=0 PPC_AFTER=fn_802AB73C:a3+0=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
struct Actor;
Actor* fn_80099780(const char* type, const char* model, const char* name2, const char* script, Vec3f* pos, U32 word, float yaw);   // in a5=3   spawn an actor
void fn_801BBA44(void* p);               // delete[]
void fn_802AB564(void*, void*, void*);   // push an object result
float fn_802AB6B8(void*, void*);         // pop a float argument
char* fn_802AB73C(void*, void*, S32*);   // out a3=1   pop a string argument (sets *owned when it must be freed)
}
// Script command "spawn": pops the yaw, the position (z, y, x) and four strings (script, extra name, model, class
// name), creates the actor with the owner's id (+0xc8 -> +0x408, -1 without an owner), frees the strings that
// were allocated for the call and pushes the actor.
static inline F32& Inline1(Vec3f& pos) { return pos.x; }
static inline float Inline2(char* vm, void* ctx, Vec3f& pos) { float yaw = fn_802AB6B8(vm, ctx); pos.z = fn_802AB6B8(vm, ctx); pos.y = fn_802AB6B8(vm, ctx); return yaw; }
extern "C" void fn_8009932C(char* vm, void* ctx)
{
    Vec3f pos;
    float yaw = Inline2(vm, ctx, pos);
    Inline1(pos) = fn_802AB6B8(vm, ctx);
    PORT_TEMP0(S32, own1);
    PORT_TEMP0(S32, own2);
    PORT_TEMP0(S32, own3);
    PORT_TEMP0(S32, own4);
    char* script = fn_802AB73C(vm, ctx, &own1);
    char* name2 = fn_802AB73C(vm, ctx, &own2);
    char* model = fn_802AB73C(vm, ctx, &own3);
    char* type = fn_802AB73C(vm, ctx, &own4);
    U32 word = 0xffffffff;
    if (F(GP(char), vm, 0xc8) != 0) word = F(U32, F(GP(char), vm, 0xc8), 0x408);
    Actor* o = fn_80099780(type, model, name2, script, &pos, word, yaw);
    if (own4 != 0 && type != 0) fn_801BBA44(type);
    if (own3 != 0 && model != 0) fn_801BBA44(model);
    if (own2 != 0 && name2 != 0) fn_801BBA44(name2);
    if (own1 != 0 && script != 0) fn_801BBA44(script);
    fn_802AB564(vm, ctx, o);
}
