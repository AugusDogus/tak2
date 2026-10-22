#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801A9B48(void* o);
void AISetStreamVolLeft(int v);
void AISetStreamVolRight(int v);
void AISetStreamPlayState(int v);
}
// Marks the stream playing (+0x3c) and starts it at the stored volume when it has a source (+0x38); returns 1.
extern "C" int fn_80262E74(char* o)
{
    PORT_F(S32, o, 0x3c) = 1;
    if (PORT_F(S32, o, 0x38)) {
        fn_801A9B48(o);
        AISetStreamVolLeft(PORT_F(unsigned char, o, 0x54));
        AISetStreamVolRight(PORT_F(unsigned char, o, 0x54));
        AISetStreamPlayState(1);
    }
    return 1;
}
