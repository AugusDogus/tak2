#include "port/types.h"
extern "C" {
void fn_8023D6B0(void* o, void* p);
void fn_8029B3C8(void* a, int b);
void fn_80272B20(void* p);
void fn_802801E8(void* c, int v);
}
// Tears down the owner (+0x80) and the controller (+0xa4).
extern "C" void fn_8023AD9C(char* o)
{
    fn_8023D6B0(o, PORT_F(char*, o, 0x80));
    char* p = PORT_F(char*, o, 0x80);
    if (p && !PORT_F(S32, o, 0xa4)) {
        fn_8029B3C8(p, 0);
        fn_80272B20(PORT_F(char*, o, 0x80));
    }
    if (PORT_F(S32, o, 0xa4)) fn_802801E8(PORT_F(char*, o, 0xa4), 3);
    PORT_F(S32, o, 0xa4) = 0;
}
