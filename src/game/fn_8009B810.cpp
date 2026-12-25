#include "port/types.h"
#include "math/vec.h"
struct Prop;
struct Level { S32 f0, id; bool Is(int n) const { return id == n; } };
struct Game { char p0[0x3a0]; GP(Level) level; };
struct Blast { S32 kind, who; Vec3f pos; F32 radius; };
extern "C" {
extern GP(Game) gWorld;
void fn_8009A874(Prop*, int);
void fn_8020B464(Prop*, int, void*, void*);     // base message handler
}
struct PropDef { char p0[8]; U32 flags; };
struct Model { U16 f0, flags; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
struct Prop {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[8];
    S32 limited, uses;   // 0x8c
    char p94[0x410 - 0x94];
    S32 f410;
    char p414[0x4b0 - 0x414];
    S32 f4b0;
    char p4b4[0x5dc - 0x4b4];
    GP(PropDef) def;
    char p5e0[0x5f0 - 0x5e0];
    Vec3f home;          // 0x5f0
    char p5fc[0x604 - 0x5fc];
    S32 explosive;       // 0x604
    S32 armed;
    F32 fuse;            // 0x60c
    char p610[0x640 - 0x610];
    F32 timer;
    bool Spent() const
    {
        bool r = false;
        if (limited && uses <= 0) r = true;
        return r;
    }
};
// Message handler of a breakable/physics prop (o), after the base handler: a blast (0xb0015) within its radius
// (data: centre +8, radius +0x14) on a live, enabled prop with +0x604 set records the nearest blast delay
// (distance * 0.2) in +0x60c (+0x608 = pending). Messages 0xc0039 / 0xa014e put the prop back at its start
// position (+0x5f0) in levels 2, 8, 0x15, 0x26, 0x27, 0x28 and, for type flag 0x400000, restart a running timer
// +0x640 at 0.001. Message 0x2000c on a prop with type flag 0x4000000 and +0x410 set triggers it (+0x4b0 = 1).
extern "C" void fn_8009B810(Prop* o, int msg, Blast* data, void* arg)
{
    fn_8020B464(o, msg, data, arg);
    if (msg == 0xb0015 && o->explosive && !o->Spent() && (o->model->flags & 1) == 0) {
        float d2 = LenSq(o->pos - data->pos);
        if (d2 < data->radius * data->radius) {
            float delay = sqrtf(d2) * 0.2f;
            if (o->armed) {
                if (delay < o->fuse) o->fuse = delay;
            } else {
                o->armed = 1;
                o->fuse = delay;
            }
        }
    }
    if (msg == 0xc0039 || msg == 0xa014e) {
        Level* l = gWorld->level;
        if (l->Is(2) || l->Is(8) || l->Is(0x15) || l->Is(0x26) || l->Is(0x27) || l->Is(0x28))
            o->pos = o->home;
        if (o->def && (o->def->flags & 0x400000) && o->timer != 0.0f) o->timer = 0.001f;
    }
    if (msg == 0x2000c && (o->def->flags & 0x4000000) && o->f410) {
        o->f4b0 = 1;
        fn_8009A874(o, 0);
    }
}
