#include "port/types.h"
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0x92600000,fn_80293088=0x92700000 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600004=0x92610000,0x92600008=1,0x92610000=0x92620000,0x9262015c=0x92630000,0x92630000=0,0x92630004=0,0x92630008=0,0x92500000=0x92640000,0x92640004=0x92650000,0x92620000=0x92640000
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0x92600000,fn_80293088=0 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x9262015c=0x92630000,0x92630000=0x42c80000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/5 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600004=0x92610000,0x92600008=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1000.0 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92700000/0 PPC_SEEDSTUB=1 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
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
extern Timing lbl_803D525C;           // frame timing
extern Kinds lbl_803D6A08;
int fn_802AB650(Script*, void*);
float fn_802AB6B8(Script*, void*);
void fn_802AB564(Script*, void*, int);
void fn_802AB5A4(Script*, void*, float);
Group* fn_800B6220(int);              // find group by id
void* fn_80293088(const char* name, Vec3f* pos, int, int, int, int, int, int, int);  // spawn
Vec3f fn_80294D1C(void* obj);         // position
void fn_80294BF0(void* obj);          // remove
void fn_80294CC4(void* obj, Vec3f* p);  // set position
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

static inline void Or(bool& f, bool a, bool b) { f = a | b; }

// Script (cage, timer, index, group): when there is no cage and the timer has expired, spawn a
// Woody2Cage at the next group member within 50 units of the caller (only if the caller or some
// member is of kind lbl_803D6A08+0x8c). Then fly the cage towards the caller's head (speed 1-8 by
// distance); on arrival remove it and restart the timer 1s from now. Returns (cage, timer, index).
extern "C" void fn_8000F4A0(Script* a, void* b)
{
    void* cage = PORT_PTR(void, fn_802AB650(a, b));
    float timer = fn_802AB6B8(a, b);
    int index = fn_802AB650(a, b);
    int id = fn_802AB650(a, b);
    Actor* self = a->self;
    if (!cage) {
        if (lbl_803D525C.time > timer) {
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
                            cage = fn_80293088("Woody2Cage", ep, 0, 0, 0, 0, 1, 0, -1);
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
        pos += d * lbl_803D525C.dt;
        if (LenSq(goal - pos) < 0.0625f) {
            fn_80294BF0(cage);
            cage = 0;
            timer = lbl_803D525C.time + 1.0f;
        } else {
            fn_80294CC4(cage, &pos);
        }
    }
    fn_802AB564(a, b, (int)cage);
    fn_802AB5A4(a, b, timer);
    fn_802AB564(a, b, index);
}
