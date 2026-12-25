#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
struct Ent {
    char p0[0x34];
    Vec3f pos;          // +0x34
    Mtx33 rot;          // +0x40
    char p64[0x27c - 0x64];
    Vec3f world;        // +0x27c
    Vec3f vel;          // +0x288
    void SetVel(const Vec3f& v) { vel = v; world = vel * rot + pos; }
};
// Sets the entry's velocity (+0x288) from the channel vector (z first) and recomputes its world velocity (+0x27c) = velocity rotated by the matrix at +0x40 plus the position (+0x34).
extern "C" void fn_801D9860(char* o, int ch)
{
    float z = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float x = fn_802AB6B8(o, ch);
    Ent* g = (Ent*)fn_801D5FBC(o, ch, 0);
    g->SetVel(Vec3f(x, y, z));
}
