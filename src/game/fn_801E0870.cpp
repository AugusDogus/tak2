#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801CC020(char* reg, const char* name, int kind);
void fn_802AB564(void* o, int ch, char* v);
}
// Sets the channel to the registry object named by the name argument.
extern "C" void fn_801E0870(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    fn_802AB564(o, ch, fn_801CC020(lbl_803D53E4, name, 0));
}
