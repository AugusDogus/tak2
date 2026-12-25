#include "port/types.h"
#include "math/vec.h"
struct Kind { char pad[0xc]; S32 id; };
struct Model { char pad[0x94]; GP(Kind) kind; };
struct Actor {
    char pad0[0x34];
    Vec3f pos;
    char pad40[0x80 - 0x40];
    GP(Model) model;
    char pad84[0x14c - 0x84];
    F32 height;
    char pad150[0x15c - 0x150];
    GP(Vec3f) center;
    int KindId() const { return model->kind->id; }
};
struct Script { char pad[0xc8]; GP(Actor) self; };
struct RingEnt { GP(Actor) obj; char pad[0x14]; };
struct Ring {
    GP(RingEnt) data;
    S32 count;
    int Count() const { return count; }
    int Wrap(int k) const {
        int c = count;
        while (k < 0) k += c;
        while (k >= c) k -= c;
        return k;
    }
    RingEnt& Get(int i) const { i = Wrap(i); return data[i]; }
};
struct Group { S32 pad; Ring ring; };
struct Timing { char pad[0x1c]; F32 dt; F32 time; };
struct Kinds { char pad[0x8c]; S32 woody; };
extern "C" {
extern Timing gTime;           // frame timing
extern Kinds lbl_803D6A08;
int ts_PopInt(Script*, void*);
float ts_PopFloat(Script*, void*);
void ts_PushInt(Script*, void*, int);
void ts_PushFloat(Script*, void*, float);
Group* fn_800B6220(int);              // find group by id
void* ParticleEmitter_Create(const char* name, Vec3f* pos, int, int, int, int, int, int, int);  // spawn
Vec3f fn_80294D1C(void* obj);         // position
int ParticleEmitter_Kill(void* obj);          // remove
int Emitter__SetWorldPosition(void* obj, Vec3f* p);  // set position
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

static inline void Or(bool& f, bool a, bool b) { f = a | b; }

// Script (cage, timer, index, group): when there is no cage and the timer has expired, spawn a
// Woody2Cage at the next group member within 50 units of the caller (only if the caller or some
// member is of kind lbl_803D6A08+0x8c). Then fly the cage towards the caller's head (speed 1-8 by
// distance); on arrival remove it and restart the timer 1s from now. Returns (cage, timer, index).
extern "C" void Cage__AdvanceMagicEmitter(Script* a, void* b)
{
    void* cage = PORT_PTR(void, ts_PopInt(a, b));
    float timer = ts_PopFloat(a, b);
    int index = ts_PopInt(a, b);
    int id = ts_PopInt(a, b);
    Actor* self = a->self;
    if (!cage) {
        if (gTime.time > timer) {
            bool found = self->KindId() == lbl_803D6A08.woody;
            Group* g = fn_800B6220(id);
            if (g) {
                if (g->ring.Count() > 0) {
                    for (int i = 0; !found && i < g->ring.Count(); i++) {
                        bool was = found;
                        Or(found, was, g->ring.Get(i).obj->KindId() == lbl_803D6A08.woody);
                    }
                    if (found) {
                        if (index >= g->ring.Count()) index = 0;
                        Vec3f* ep = g->ring.Get(index).obj->center;
                        index++;
                        if (!(LenSq(self->pos - *ep) > 2500.0f))
                            cage = ParticleEmitter_Create("Woody2Cage", ep, 0, 0, 0, 0, 1, 0, -1);
                    }
                }
            }
        }
    }
    if (cage) {
        Vec3f pos = fn_80294D1C(cage);
        Vec3f goal = *self->center;
        goal.y += self->height * 0.5f;
        float dist = (goal - pos).Length();
        if (dist > 2.0f) goal.y += dist * 0.6f;
        float speed = 8.0f;
        if (dist < 4.0f) {
            if (dist < 1.0f) speed = 1.0f;
            else speed = (dist - 1.0f) / 3.0f * 7.0f + 1.0f;
        }
        Vec3f d = goal - pos;
        d.Normalize();
        d *= speed;
        pos += d * gTime.dt;
        if (LenSq(goal - pos) < 0.0625f) {
            ParticleEmitter_Kill(cage);
            cage = 0;
            timer = gTime.time + 1.0f;
        } else {
            Emitter__SetWorldPosition(cage, &pos);
        }
    }
    ts_PushInt(a, b, (int)cage);
    ts_PushFloat(a, b, timer);
    ts_PushInt(a, b, index);
}
