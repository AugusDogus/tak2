#include "port/types.h"
extern "C" {
extern S32 lbl_803D5298[];
extern GP(char) lbl_80404EDC;
void fn_802C69C4(int);
}
struct Obj { char pad[0xc4]; virtual void v0(); virtual void v1(); virtual void Run(); };
struct Mgr { char pad[0xdc]; GP(Obj) obj; };
// Same pad-mode switch as fn_80066C10, then run the object at lbl_80404EDC+0xdc.
extern "C" void fn_80066D00(void)
{
    if (lbl_803D5298[0] == 0) fn_802C69C4(0);
    else fn_802C69C4(-1);
    ((Mgr*)lbl_80404EDC)->obj->Run();
}
