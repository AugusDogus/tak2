#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
struct T { virtual void v(); };
typedef void (T::*PMF)();                     // g++ 2.95 member-function pointer (delta, index, pfn / vtable offset)

// Event record (0x44 bytes; the source sits at +0x14 of the callback holder).
struct Ev {
    S32 id;
    S32 kind;
    Vec3f pos;
    Vec3f dir;
    U16 flags;
    U8 sub;
    F32 amount;
    GP(char) from;
    S32 unused;
    GP(char) to;
    F32 time;
    Vec3f extra;
};

// Fire the stored callback (unless suppressed by +0) and copy the event record at +0x14 into out, except its id and
// the unused word.
extern "C" void fn_801865BC(char* o, Ev* out) {
    if (F(S32, o, 0) == 0) (F(T*, o, 8)->*F(PMF, o, 0xc))();
    Ev* e = (Ev*)(o + 0x14);
    out->kind = e->kind;
    out->pos = e->pos;
    out->dir = e->dir;
    out->flags = e->flags;
    out->sub = e->sub;
    out->amount = e->amount;
    out->from = e->from;
    out->to = e->to;
    out->time = e->time;
    out->extra = e->extra;
}
