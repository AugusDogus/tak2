// The end of the value animators (writing a short or an unsigned int), and the guarded calls of functions and methods
// that menu entries make.
#include "game/functions.h"
#include "game/menu.h"

// The method pointers are called through a class without bases: with the class undefined the calls come out longer.
struct MenuTarget {};

// Something a menu could call a method of; a guess, only its vtable (0x80385590) and a pointer to its method are left.
struct TestMenuTarget {
    S32 unk_00;
    // vtable pointer at 0x04

    virtual void Execute();             // slot 0, 0x802C777C, empty
};

void UiShortAnimator::Apply() {
    UiAnimator::Apply();
    S16* target = shortTarget;
    if (target) *target = (int)value;
}

void UiUIntAnimator::SetUIntTarget(U32* p) { uintTarget = p; }

void UiUIntAnimator::Apply() {
    UiAnimator::Apply();
    U32* target = uintTarget;
    if (target) *target = (unsigned)value;
}

void TestMenuTarget::Execute() {}

extern "C" {

void CallMethodWithArg_802C7780(MenuTarget* target, MenuArgMethod method, int arg) {
    if (target && method) (target->*method)(arg);
}

void CallMethod_802C77CC(MenuTarget* target, MenuMethod method) {
    if (target && method) (target->*method)();
}

void CallFunctionWithArg(MenuArgFunction function, int arg) {
    if (function) function(arg);
}

void CallFunction(MenuFunction function) {
    if (function) function();
}

// Not in the game: SN's linker dropped it and kept its constant, the pointer to Execute. The code is a guess.
void TestMenuTarget__Dropped(TestMenuTarget* target)
{
    CallMethod_802C77CC((MenuTarget*)target, (MenuMethod)&TestMenuTarget::Execute);
}

}
