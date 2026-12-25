// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern char *ts_PopString(void *, void *, S32 *);
extern void *ts_PopActor(void *, void *, int);
extern int CActor_GetBoneMatrix(void *, const char *, signed char *);
extern void fn_8023BF5C(F32 *, void *, int);
extern void ts_PushFloat(void *, void *, float);
extern void Heap_DeleteArray(char *);

typedef struct Vec3 {
    F32 x;
    F32 y;
    F32 z;
} Vec3;

void Actor__GetBonePosition(void *script, void *stack) {
    struct {
        S8 bone_id;
        char pad0[7];
        Vec3 position;
        char pad1[4];
        S32 owned;
    } locals;
    char *name;
    void *actor;

    name = ts_PopString(script, stack, &locals.owned);
    actor = ts_PopActor(script, stack, 0);
    CActor_GetBoneMatrix(actor, name, &locals.bone_id);
    fn_8023BF5C(&locals.position.x, actor, (unsigned char)locals.bone_id);
    ts_PushFloat(script, stack, locals.position.x);
    ts_PushFloat(script, stack, locals.position.y);
    ts_PushFloat(script, stack, locals.position.z);
    if ((locals.owned != 0) && (name != 0)) {
        Heap_DeleteArray(name);
    }
}
}
