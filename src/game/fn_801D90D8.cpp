#include "port/types.h"
extern "C" {
extern S32 lbl_8040706C;
extern S32 lbl_80407070;
}
// Clears the two global mask bits in the owner's flag word (+0x128 of its block).
extern "C" void Protagonist__SetInteractionHintNormal(char* o)
{
    char* b = PORT_F(char*, o, 0xc8);
    int flags = ~lbl_8040706C & PORT_F(S32, b, 0x128);
    flags &= ~lbl_80407070;
    PORT_F(S32, b, 0x128) = flags;
}
