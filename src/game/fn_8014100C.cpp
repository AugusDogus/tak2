#include "port/types.h"
extern "C" char lbl_8036DA80[];               // vtable of this component
extern "C" char lbl_8036DB78[];               // vtable of the event handlers
struct Sheep;
typedef void (Sheep::*Method)();
struct Handler {
    GP(char) vt; GP(Sheep) owner; Method fn;
    void Init(Sheep* o, Method f) { vt = lbl_8036DB78; owner = o; fn = f; }
};
struct Sheep {
    GP(char) avatar; GP(char) vt; char p8[0x108]; Handler onA, onB; S32 x130, x134, x138, x13c;
    void A() asm("fn_8014233C");
    void B() asm("fn_801423F0");
};
extern "C" {
Sheep* fn_8013DBD8(Sheep*, char*, U32);       // base component constructor
int AvatarRegisterScriptFunction(char*, void (*)(), const char*, Sheep*, int);    // register a named callback on the player
void ScriptThunk_MoveSheepToTarget(), ScriptThunk_MoveSheepFromTarget(), ScriptThunk_SheepIsOn(), ScriptThunk_SheepIsOff(), ScriptThunk_SheepWearShrinkDave();   // sheep script callbacks
}
// Constructor of the sheep component (owner, id): base component, vtable, two event handlers (+0x110, +0x120),
// the five sheep script callbacks registered on the owner, and +0x134 / +0x13c cleared.
extern "C" Sheep* fn_8014100C(Sheep* s, char* owner, U32 id)
{
    fn_8013DBD8(s, owner, id);
    s->vt = lbl_8036DA80;
    s->onA.Init(s, &Sheep::A);
    s->onB.Init(s, &Sheep::B);
    s->x134 = 0;
    AvatarRegisterScriptFunction(s->avatar, ScriptThunk_MoveSheepToTarget, "MoveSheepToTarget", s, 0);
    AvatarRegisterScriptFunction(s->avatar, ScriptThunk_MoveSheepFromTarget, "MoveSheepFromTarget", s, 0);
    AvatarRegisterScriptFunction(s->avatar, ScriptThunk_SheepIsOn, "SheepIsOn", s, 0);
    AvatarRegisterScriptFunction(s->avatar, ScriptThunk_SheepIsOff, "SheepIsOff", s, 0);
    AvatarRegisterScriptFunction(s->avatar, ScriptThunk_SheepWearShrinkDave, "SheepWearShrinkDave", s, 0);
    s->x13c = 0;
    return s;
}
