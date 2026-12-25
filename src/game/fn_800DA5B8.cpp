#include "port/types.h"
#include "math/vec.h"
struct Actor { char p0[0x34]; Vec3f pos; const Vec3f& Pos() const { return pos; } };
struct Entry { GP(Actor) obj; S32 kind; S32 w[4]; };   // 0x18
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Count() const { return count; }
    T& operator[](int i) { return data[i]; }
};
struct Group { S32 id; Array<Entry> members; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Nearest other member of `kind` within sqrt(4000) units of self; 0 when none.
extern "C" Actor* fn_800DA5B8(Group* g, Actor* self, int kind)
{
    Actor* best = 0;
    float bestD = 4000.0f;
    for (int i = 0; i < g->members.Count(); i++) {
        if (g->members[i].kind == kind && g->members[i].obj != self) {
            if (!(LenSq(g->members[i].obj->pos - self->Pos()) >= bestD)) {
                bestD = LenSq(g->members[i].obj->pos - self->Pos());
                best = g->members[i].obj;
            }
        }
    }
    return best;
}
