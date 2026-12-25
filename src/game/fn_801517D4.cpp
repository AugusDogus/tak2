#include "port/types.h"
#include "math/vec.h"
struct State;
typedef void (State::*Method)();
// Result of a probe (depth below zero: nothing found).
struct Depth {
    F32 depth, u, v;
    Vec3f normal;
};
struct LazyBase {
    S32 valid;
    virtual void Set(const Depth& d);
};
// A probe result computed on demand by a member function of the owner.
struct Lazy : LazyBase {
    GP(State) owner;
    Method fn;
    Depth value;
    void Init(State* o, Method f) { fn = f; owner = o; }
};
struct Avatar {
    char p0[0x3ec];
    GP(Lazy) probe;
};
struct State {
    GP(Avatar) avatar;
    char p4[0xc];
    char s10[0x1ac];
    char s1bc[0x198];
    char s354[0x170];
    char s4c4[0x21c];
    S32 f6e0;
    Vec3f f6e4;
    Lazy lazy;       // 0x6f0
    void Probe() asm("fn_80152A6C");
};
extern "C" void fn_8011E8BC(char*);
extern "C" void fn_8015632C(char*);
extern "C" void fn_80156FA4(char*);
extern "C" void fn_8017B578(char*);
// Resets the state: installs its probe on the avatar with an empty result and resets the four sub-states.
extern "C" void fn_801517D4(State* p)
{
    Vec3f n(0.0f, 0.0f, 0.0f);
    p->lazy.Init(p, &State::Probe);
    p->avatar->probe = &p->lazy;
    Depth d;
    d.depth = -1.0f;
    d.u = 0.0f;
    d.v = 0.0f;
    d.normal = n;
    p->avatar->probe->Set(d);
    p->f6e0 = 0;
    p->f6e4.Set(0.0f, 0.0f, 0.0f);
    fn_8011E8BC(p->s10);
    fn_8015632C(p->s354);
    fn_80156FA4(p->s1bc);
    fn_8017B578(p->s4c4);
}
