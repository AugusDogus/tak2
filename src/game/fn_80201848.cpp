#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_801BDBF0(void* a, void* b, int c, int d, int e);
void fn_8023CA28(void* o);
}
// Pushes the three vectors (+0x27c, +0x428, +0x434) to the object at +0x80 after the update, unless in state 3.
extern "C" void fn_80201848(char* o)
{
    if (PORT_F(S32, o, 0x63c)) fn_801BDBF0(o + 0x434, o + 0x428, 0, 0, 2);
    if (PORT_F(S32, o, 0x630) != 3) {
        fn_8023CA28(o);
        PORT_F(Vec3f, PORT_F(char*, o, 0x80), 0x50) = PORT_F(Vec3f, o, 0x27c);
        PORT_F(Vec3f, PORT_F(char*, o, 0x80), 0x60) = PORT_F(Vec3f, o, 0x428);
        PORT_F(Vec3f, PORT_F(char*, o, 0x80), 0x6c) = PORT_F(Vec3f, o, 0x434);
    }
}
