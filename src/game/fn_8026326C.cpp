#include "port/types.h"
#include "game/vtab.h"
// Records the status in the record (+0x2c of the second argument): clears +0x40, sets +0x44 unless -3, stores it at +0x4c.
extern "C" void DvdStream__CommandCallback(int a, char* p)
{
    char* q = PORT_F(char*, p, 0x2c);
    PORT_F(S32, q, 0x40) = 0;
    if (a != -3) PORT_F(S32, q, 0x44) = 1;
    PORT_F(S32, q, 0x4c) = a;
}
