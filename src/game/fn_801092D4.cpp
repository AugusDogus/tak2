#include "port/types.h"
#include "math/vec.h"
struct A { char pad[8]; Vec3f pos; }; struct Q { char pad[0x8c]; Vec3f pos; Vec3f GetPos() const { return pos; } };
extern "C" Vec3f fn_801092D4(A* a, Q* q, float t) { if (!(__builtin_fabsf(t) >= 1e-07f)) return q->pos; return q->GetPos() + a->pos; }
// ppcdiff-run: PPC_ARGS=f1=0.0
