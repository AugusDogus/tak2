#include "port/types.h"
extern "C" {
extern F32 lbl_8037C984[];
void fn_80208F18(char* e, char* g, float f, int b);
}
// Clears the owner's block with the default value and alpha 0xff.
extern "C" void fn_801DA404(char* o)
{
    fn_80208F18(PORT_F(char*, o, 0xc8), 0, lbl_8037C984[0], 0xff);
}
