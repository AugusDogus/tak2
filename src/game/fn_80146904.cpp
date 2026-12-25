#include "port/types.h"
extern "C" {
extern char lbl_8036D838[];                   // vtable of this component
extern char lbl_8036D958[], lbl_8036D940[];   // vtables of the two state handler classes
extern char lbl_8036D928[];                   // vtable of the animation event handlers
}
struct Player;
struct State;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036D958; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036D940; owner = o; fn = f; } };
extern "C" int AvatarRegisterScriptMethod(void*, void*, const char*, int);   // register a named member handler on the player
struct EventFunctor : Functor {
    void Clear() { vt = lbl_8036D928; owner = 0; fn = 0; }
    EventFunctor* Set(State* o, Handler f) { owner = o; fn = f; return this; }
};
struct Timers { char d[0xe8]; Timers* Init() asm("fn_80119EA8"); };
struct State {
    GP(Player) pl;
    GP(char) vt;
    FunctorA onA, onB, onC;
    FunctorB onD;
    EventFunctor compute, smooth, finish, visibility, place, action, pickup, camera, gremlin, stumble;
    char pe8[0xc];
    S32 state;                                // +0xf4
    S32 next;                                 // +0xf8
    char pfc[0x20];
    S32 arg;                                  // +0x11c
    Timers timers;
    void A() asm("fn_801475E8");
    void B() asm("fn_80147678");
    void C() asm("fn_801476C8");
    void D() asm("fn_801477F4");
    void ComputeSmoothTransition() asm("ComputeSmoothTransition_80148234");
    void SmoothTransition() asm("SmoothTransition_80148510");
    void SmoothTransitionFinish() asm("SmoothTransitionFinish_80148648");
    void SetPickupObjectVisibility() asm("SetPickupObjectVisibility_801486A4");
    void ShowPlaceObject() asm("ShowPlaceObject_80148760");
    void DoActionPickup() asm("DoActionPickup_80148810");
    void PickupObject() asm("PickupObject_80148834");
    void SetCamera() asm("SetCamera_80148FE8");
    void GremlinAttack() asm("GremlinAttack_8014900C");
    void StumbleToTarget() asm("StumbleToTarget_80149434");
};
// Player state object constructor (owner at +0, argument at +0x11c): four fixed callbacks at +8..+0x38, a sub-object
// at +0x120 and ten named handlers at +0x48..+0xd8 registered with the owner.
extern "C" State* fn_80146904(State* p, Player* owner, S32 arg)
{
    p->pl = owner;
    p->vt = lbl_8036D838;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->onD.Init(p, &State::D);
    p->compute.Clear();
    p->smooth.Clear();
    p->finish.Clear();
    p->visibility.Clear();
    p->place.Clear();
    p->action.Clear();
    p->pickup.Clear();
    p->camera.Clear();
    p->gremlin.Clear();
    p->stumble.Clear();
    p->arg = arg;
    p->timers.Init();
    p->state = 0;
    p->next = 0;
    AvatarRegisterScriptMethod(p->pl, p->compute.Set(p, &State::ComputeSmoothTransition), "ComputeSmoothTransition", 0);
    AvatarRegisterScriptMethod(p->pl, p->smooth.Set(p, &State::SmoothTransition), "SmoothTransition", 0);
    AvatarRegisterScriptMethod(p->pl, p->finish.Set(p, &State::SmoothTransitionFinish), "SmoothTransitionFinish", 0);
    AvatarRegisterScriptMethod(p->pl, p->visibility.Set(p, &State::SetPickupObjectVisibility), "SetPickupObjectVisibility", 0);
    AvatarRegisterScriptMethod(p->pl, p->place.Set(p, &State::ShowPlaceObject), "ShowPlaceObject", 0);
    AvatarRegisterScriptMethod(p->pl, p->action.Set(p, &State::DoActionPickup), "DoActionPickup", 0);
    AvatarRegisterScriptMethod(p->pl, p->pickup.Set(p, &State::PickupObject), "PickupObject", 0);
    AvatarRegisterScriptMethod(p->pl, p->camera.Set(p, &State::SetCamera), "SetCamera", 0);
    AvatarRegisterScriptMethod(p->pl, p->gremlin.Set(p, &State::GremlinAttack), "GremlinAttack", 0);
    AvatarRegisterScriptMethod(p->pl, p->stumble.Set(p, &State::StumbleToTarget), "StumbleToTarget", 0);
    return p;
}
