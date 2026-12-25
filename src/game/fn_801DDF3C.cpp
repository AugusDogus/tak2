#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
int fn_801F8B64(void* g);
float fn_801FCC18(void* g, float len, float f);
void Mover__CompactStateList(void* t);
float atan2f(float x, float z);
int fn_801FB248(void* t, float yaw, float f, int z);
void ts_PushInt(void* o, int ch, int v);
}
// Fixed pointer table, embedded in the target at +0x3c.
struct Table { GP(char) d[4]; void Set(int i, char* s) { d[i] = s; } };
struct Target {
    char pad[8];
    GP(char) source;
    GP(char) dest;
    char pad2[0x2c];
    Table tab;
    void SetSource(char* s) { source = s; Mover__CompactStateList(this); }
    void SetSlot(int i, char* s) { tab.Set(i, s); Mover__CompactStateList(this); }
};
struct Owner { char pad[0x34]; Vec3f pos; char pad2[0x584 - 0x40]; GP(Target) target; };
static inline float LengthXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
static inline float Heading(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
// Aims the owner's target (+0x584) at a point (channel x/z, y = default; or the entry's position when it has one): sets its source and first slot, computes the distance and heading to the point, runs fn_801FB248, clears the target again and sets the channel to the result.
extern "C" void Mover__IsPathClear(char* o, int ch)
{
    Vec3f P;
    Vec3f* pp = &P;
    char* slot = ts_PopActor(o, ch, 1);
    float f = ts_PopFloat(o, ch);
    pp->z = ts_PopFloat(o, ch);
    P.x = ts_PopFloat(o, ch);
    char* e = ts_PopActor(o, ch, 1);
    pp->y = 0.0f;
    if (e) P = PORT_F(Vec3f, e, 0x34);
    Owner* g = PORT_F(Owner*, o, 0xc8);
    fn_801F8B64(g);
    Vec3f* pos = &g->pos;
    float dist = fn_801FCC18(g, LengthXZ(*pos - P), f);
    g->target->SetSource(e);
    g->target->SetSlot(0, slot);
    float z = pp->z - pos->z;
    float x = P.x - pos->x;
    float r = Heading(x, z);
    int h = fn_801FB248(g->target, r, dist, 0);
    g->target->SetSource(0);
    g->target->dest = 0;
    g->target->SetSlot(0, 0);
    ts_PushInt(o, ch, h);
}
