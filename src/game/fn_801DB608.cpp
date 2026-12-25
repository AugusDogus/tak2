// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern char *fn_802AB73C(void *, void *, S32 *);
extern void *fn_801D5FBC(void *, void *, int);
extern int fn_8023B958(void *, const char *, signed char *);
extern void fn_8023BF5C(F32 *, void *, int);
extern void fn_802AB5A4(void *, void *, float);
extern void fn_801BBA44(char *);

typedef struct Vec3 {
    F32 x;
    F32 y;
    F32 z;
} Vec3;

void fn_801DB608(void *script, void *stack) {
    struct {
        S8 bone_id;
        char pad0[7];
        Vec3 position;
        char pad1[4];
        S32 owned;
    } locals;
    char *name;
    void *actor;

    name = fn_802AB73C(script, stack, &locals.owned);
    actor = fn_801D5FBC(script, stack, 0);
    fn_8023B958(actor, name, &locals.bone_id);
    fn_8023BF5C(&locals.position.x, actor, (unsigned char)locals.bone_id);
    fn_802AB5A4(script, stack, locals.position.x);
    fn_802AB5A4(script, stack, locals.position.y);
    fn_802AB5A4(script, stack, locals.position.z);
    if ((locals.owned != 0) && (name != 0)) {
        fn_801BBA44(name);
    }
}
}
