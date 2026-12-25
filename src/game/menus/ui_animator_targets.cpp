// The end of the value animators (writing a short or an unsigned int), and the guarded calls of functions and methods
// that menu entries make.
#define OWNS_802C76AC
#include "game/functions.h"
#include "game/menu.h"

// The method pointers are called through a class without bases: with the class undefined the calls come out longer.
struct MenuTarget {};

extern "C" void UiShortAnimator__Apply(UiShortAnimator* self) {
    self->UiAnimator::Apply();
    S16* target = self->shortTarget;
    if (target) *target = (int)self->value;
}

void UiUIntAnimator::SetUIntTarget(U32* p) { uintTarget = p; }

// UiUIntAnimator::Apply
extern "C" void UiUIntAnimator__Apply(UiUIntAnimator* self) {
    self->UiAnimator::Apply();
    U32* target = self->uintTarget;
    if (target) *target = (unsigned)self->value;
}

extern "C" {

// The only virtual function of the class with the vtable at 0x80385590.
void fn_802C777C() {}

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

}
