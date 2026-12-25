#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 id, mask; };
struct Rider {
    U32 type;
    char p4[0x34 - 4];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;           // 0x64
    const Vec3f& Pos() const { return pos; }
    float FallSpeed() const { return vel.y; }
    char p70[0x80 - 0x70];
    GP(char) info;       // 0x80
    char p84[0x10c - 0x84];
    U32 flags;           // 0x10c
    char p110[0x538 - 0x110];
    S32 path;            // 0x538
};
struct Teeter {
    char p0[0x34];
    Vec3f pos;
    char p40[0x70 - 0x40];
    Vec3f vel;           // 0x70
    char p7c[0x250 - 0x7c];
    S32 active;
    char p254[0x25c - 0x254];
    S32 hasTarget;       // 0x25c
    char p260[0x2a0 - 0x260];
    F32 tilt;            // 0x2a0
    F32 heading;
    char p2a8[0x380 - 0x2a8];
    Vec3f target;        // 0x380
    F32 targetSpeed;     // 0x38c
    char p390[0x4ec - 0x390];
    S32 seesaw;          // 0x4ec: tilts about one axis only
    F32 f4f0;
    F32 mass;            // 0x4f4
    F32 minX, maxX, minZ, maxZ;     // 0x4f8
    F32 initX;           // 0x508
    F32 maxSpeed;        // 0x50c
    F32 lastHeading;     // 0x510
    Vec3f normal;        // 0x514
    F32 offset;
    GP(Rider) riders[5]; // 0x524
    S32 count;           // 0x538
    F32 torque;          // 0x53c
    Vec3f lastVel;       // 0x540
    U32 startTime;       // 0x54c
    S32 f550;
    Vec3f push;          // 0x554
    S32 f560;
};

extern "C" {
extern TypeId kClass_Simple[];            // class id / mask (light rider)
extern TypeId kClass_Mover[];            // class id / mask (rider that can be launched)
void DebugPrintf(const char*, ...);       // debug print
int fn_801E4E28(Rider*, Vec3f*, float);  // launch a rider
void fn_80207ACC(Teeter*, Rider*);
}
static inline bool IsA(Rider* o, TypeId& t) { return (o->type & t.mask) == t.id; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// A rider (o) lands on a teeter board. The riders' inertia is summed (weight 4 for class kClass_Simple, 10
// otherwise); a board with a target launches the free riders of class kClass_Mover on the other side. With room for
// the newcomer it is added, and unless the board is already at the stop on its side, a newcomer falling faster than
// the board moves there sets the angular speed by conservation of angular momentum (weight 10).
extern "C" void fn_800A63DC(Teeter* s, Rider* o)
{
    float d = Dot(o->Pos(), s->normal) + s->offset;
    float inertia = s->mass;
    for (int i = 0; i < s->count; i++) {
        float a = Dot(s->riders[i]->pos, s->normal) + s->offset;
        float w = IsA(s->riders[i], kClass_Simple[0]) ? 4.0f : 10.0f;
        inertia += w * a * a;
        if (s->hasTarget) {
            Rider* r = s->riders[i];
            if (IsA(r, kClass_Mover[0]) && !r->path && !(a * d >= 0.0f))
                fn_801E4E28(r, &s->target, s->targetSpeed);
        }
    }
    if (s->count <= 4) {
        s->riders[s->count] = o;
        bool stop = false;
        if (!(d > 0.0f))
            stop = s->tilt >= s->maxX;
        else if (!(s->tilt > s->minX))
            stop = true;
        if (!stop && !(d * s->vel.x - o->FallSpeed() <= 0.0f)) {
            float m = d * 10.0f;
            s->vel.x = (s->vel.x * inertia + m * o->vel.y) / (m * d + inertia);
        }
        DebugPrintf("CTeeter::ProtagonistOn() : added [%s] [%d]\n", o->info + 0xd0, s->count + 1);
        s->count++;
        o->flags |= 0x20000;
    }
    fn_80207ACC(s, o);
}
