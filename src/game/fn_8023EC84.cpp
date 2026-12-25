#include "port/types.h"
#include "game/vtab.h"
// Inserts the entry p at the head of the list when both sides have a controller of the same kind (byte +0xc8 of the +0x34/+0xd8 chain).
extern "C" int BoneChain__LinkIfSameRoot(char* o, char* p)
{
    char* a = PORT_F(char*, o, 0xc);
    if (a && p) {
        char* b = PORT_F(char*, p, 0xc);
        if (b) {
            unsigned char ka = PORT_F(unsigned char, PORT_F(char*, PORT_F(char*, a, 0x34), 0xd8), 0xc8);
            unsigned char kb = PORT_F(unsigned char, PORT_F(char*, PORT_F(char*, b, 0x34), 0xd8), 0xc8);
            if (ka == kb) {
                PORT_F(S32, p, 0) = PORT_F(S32, o, 0);
                PORT_F(char*, o, 0) = p;
                return 1;
            }
        }
    }
    return 0;
}
