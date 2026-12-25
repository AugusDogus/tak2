#include "port/types.h"
extern "C" {
extern F32 lbl_8037C984[];
void fn_80208F18(char* e, char* g, int b, float f);
}
// Clears the owner's block with the default value and alpha 0xff.
extern "C" void Simple__ClearCarrier(char* o)
{
    fn_80208F18(PORT_F(char*, o, 0xc8), 0, 0xff, lbl_8037C984[0]);
}
