#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803823A8[], lbl_80382AC8[];
char* fn_80265AF8(void* o, int a);
}
// Sets the two table pointers (+0x28, +0x30) and runs the base step.
extern "C" char* fn_8026B6E8(char* o, int a)
{
    PORT_F(char*, o, 0x28) = lbl_803823A8;
    PORT_F(char*, o, 0x30) = lbl_80382AC8;
    return fn_80265AF8(o, a);
}
