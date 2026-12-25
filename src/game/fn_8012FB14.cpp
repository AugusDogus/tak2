#include "port/types.h"
extern "C" {
extern char lbl_8036C5B0[];              // vtable of this class
extern char lbl_8036C6A8[], lbl_8036C690[];     // vtables of the two event functor classes
extern char lbl_8036D610[];              // vtable of the property base
extern char lbl_8036C670[], lbl_8036C650[], lbl_8036C630[];    // vtables of the properties (ground hit, S32, F32)
}
struct State;
struct Player;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct EventFn : Functor { void Init(State* o, Handler f) { vt = lbl_8036C6A8; owner = o; fn = f; } };
struct NamedFn : Functor {
    void Clear() { vt = lbl_8036C690; owner = 0; fn = 0; }
    NamedFn* Set(State* o, Handler f) { owner = o; fn = f; return this; }
};
struct Hit { S32 obj; S32 sub; char p8[0x3c]; void Clear() { sub = 0; } };
// property: base part (link, vtable), an empty target and the last value
struct PropBase {
    S32 link;
    GP(char) vt;
    void Init() { vt = lbl_8036D610; link = 0; }
};
struct Prop : PropBase { GP(State) owner; Handler fn; };
struct HitProp : Prop { Hit value; void Init() { PropBase::Init(); vt = lbl_8036C670; value.Clear(); owner = 0; fn = 0; } };
struct IntProp : Prop { S32 value; void Init() { PropBase::Init(); vt = lbl_8036C650; owner = 0; fn = 0; } };
struct FloatProp : Prop { F32 value; void Init() { PropBase::Init(); vt = lbl_8036C630; owner = 0; fn = 0; } };
struct State {
    GP(Player) pl;
    GP(char) vt;
    EventFn on[18];
    char p128[0x518];
    char c640[0x348];
    char c988[0x140];
    char cac8[0x4d4];
    char cf9c[0x138];
    char c10d4[0x130];
    char c1204[0x178];
    char c137c[0x154];
    char c14d0[0x138];
    char c1608[0x234];
    char c183c[0x21c];
    char c1a58[0x18c];
    char c1be4[0x200];
    char c1de4[0x1d4];
    char c1fb8[0x508];
    char c24c0[0x174];
    char c2634[0x1a8];
    S32 numDirs;
    S32 dirs;
    char p27e4[0x44];
    S32 ground;
    char p282c[0xc4];
    char c28f0[0x84];
    S32 ids[2];
    S32 sound;
    char p2980[4];
    NamedFn trackFeet, proneOrient, wallOrient, overrideZVel;
    HitProp probe;
    IntProp onGround;
    FloatProp height, speed;
    IntProp control;
    void On8013070C() asm("fn_8013070C");
    void On80130734() asm("fn_80130734");
    void On80130828() asm("fn_80130828");
    void On80130854() asm("fn_80130854");
    void On80130880() asm("fn_80130880");
    void On801308AC() asm("fn_801308AC");
    void On801308D8() asm("fn_801308D8");
    void On80130904() asm("fn_80130904");
    void On80130930() asm("fn_80130930");
    void On80130AAC() asm("fn_80130AAC");
    void On80130740() asm("fn_80130740");
    void On8013079C() asm("fn_8013079C");
    void On801307F8() asm("fn_801307F8");
    void On80130B44() asm("fn_80130B44");
    void On80130BBC() asm("fn_80130BBC");
    void On80130BE4() asm("fn_80130BE4");
    void On80130C3C() asm("fn_80130C3C");
    void On80130978() asm("fn_80130978");
    void TrackFeet() asm("TrackFeet_801398A4");
    void ProneOrient() asm("GetProneOrientation");
    void WallOrient() asm("GetWallOrientation");
    void OverrideZVel() asm("OverrideZVel_80139A34");
};
extern "C" {
int fn_8012A5B4(char*, Player*, State*);
int fn_8014100C(char*, Player*, State*);
int fn_8015AE54(char*, Player*, State*);
int fn_801512A8(char*, Player*, State*);
int fn_80157BD8(char*, Player*, State*);
int fn_8010936C(char*, Player*, State*);
int fn_80129374(char*, Player*, State*);
int fn_8013E568(char*, Player*, State*);
int fn_80160770(char*, Player*, State*);
int fn_80158F8C(char*, Player*, State*);
int fn_8015A8D4(char*, Player*, State*);
int fn_8015E044(char*, Player*, State*);
int fn_8015C798(char*, Player*, State*);
int fn_80161CF0(char*, Player*, State*);
int fn_8000435C(char*, Player*, State*);
int fn_8017C568(char*, Player*, State*);
int fn_8013D680(char*, char*);
int AvatarRegisterScriptFunction(Player*, void (*)(), const char*, State*, int);     // register an animation event callback
int AvatarRegisterScriptMethod(Player*, NamedFn*, const char*, int);               // register a functor by name
void ScriptThunk_Footprint();
void ScriptThunk_RollParticle();
void ScriptThunk_SlideParticle();
void ScriptThunk_LandParticle();
void ScriptThunk_TestFootprint();
void ScriptThunk_JumpLaunch();
void ScriptThunk_VariableHeightJump();
void ScriptThunk_MidAirDashLaunch();
void ScriptThunk_HitTripWire();
void ScriptThunk_SetZVel();
void ScriptThunk_SetYVel();
}
// Constructor of the player state block (pl = owner at +0): 18 event functors at +8, the thirteen ability components
// and their helpers, four named functors at +0x2984 and five properties, then the animation event callbacks and the
// four named functors are registered with the player.
extern "C" State* fn_8012FB14(State* s, Player* pl)
{
    s->pl = pl;
    s->vt = lbl_8036C5B0;
    s->on[0].Init(s, &State::On8013070C);
    s->on[1].Init(s, &State::On80130734);
    s->on[2].Init(s, &State::On80130828);
    s->on[3].Init(s, &State::On80130854);
    s->on[4].Init(s, &State::On80130880);
    s->on[5].Init(s, &State::On801308AC);
    s->on[6].Init(s, &State::On801308D8);
    s->on[7].Init(s, &State::On80130904);
    s->on[8].Init(s, &State::On80130930);
    s->on[9].Init(s, &State::On80130AAC);
    s->on[10].Init(s, &State::On80130740);
    s->on[11].Init(s, &State::On8013079C);
    s->on[12].Init(s, &State::On801307F8);
    s->on[13].Init(s, &State::On80130B44);
    s->on[14].Init(s, &State::On80130BBC);
    s->on[15].Init(s, &State::On80130BE4);
    s->on[16].Init(s, &State::On80130C3C);
    s->on[17].Init(s, &State::On80130978);
    fn_8012A5B4(s->c640, pl, s);
    fn_8014100C(s->c988, pl, s);
    fn_8015AE54(s->cac8, pl, s);
    fn_801512A8(s->cf9c, pl, s);
    fn_80157BD8(s->c10d4, pl, s);
    fn_8010936C(s->c1204, pl, s);
    fn_80129374(s->c137c, pl, s);
    fn_8013E568(s->c14d0, pl, s);
    fn_80160770(s->c1608, pl, s);
    fn_80158F8C(s->c183c, pl, s);
    fn_8015A8D4(s->c1a58, pl, s);
    fn_8015E044(s->c1be4, pl, s);
    fn_8015C798(s->c1de4, pl, s);
    fn_80161CF0(s->c1fb8, pl, s);
    fn_8000435C(s->c24c0, pl, s);
    fn_8017C568(s->c2634, pl, s);
    fn_8013D680(s->c28f0, (char*)pl + 0x138);
    s->trackFeet.Clear();
    s->proneOrient.Clear();
    s->wallOrient.Clear();
    s->overrideZVel.Clear();
    s->probe.Init();
    s->onGround.Init();
    s->height.Init();
    s->speed.Init();
    s->control.Init();
    s->ground = 0;
    s->dirs = 0;
    s->numDirs = 0;
    for (unsigned i = 0; i < 2; i++) s->ids[i] = 0;
    s->sound = 0;
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_Footprint, "Footprint", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_RollParticle, "RollParticle", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_SlideParticle, "SlideParticle", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_LandParticle, "LandParticle", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_TestFootprint, "TestFootprint", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_JumpLaunch, "JumpLaunch", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_VariableHeightJump, "VariableHeightJump", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_MidAirDashLaunch, "MidAirDashLaunch", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_HitTripWire, "HitTripWire", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_SetZVel, "SetZVel", s, 0);
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_SetYVel, "SetYVel", s, 0);
    AvatarRegisterScriptMethod(s->pl, s->trackFeet.Set(s, &State::TrackFeet), "TrackFeet", 0);
    AvatarRegisterScriptMethod(s->pl, s->proneOrient.Set(s, &State::ProneOrient), "GetProneOrientation", 0);
    AvatarRegisterScriptMethod(s->pl, s->wallOrient.Set(s, &State::WallOrient), "GetWallOrientation", 0);
    AvatarRegisterScriptMethod(s->pl, s->overrideZVel.Set(s, &State::OverrideZVel), "OverrideZVel", 0);
    return s;
}
