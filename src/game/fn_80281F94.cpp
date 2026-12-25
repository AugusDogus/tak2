#include "port/types.h"
#include "game/vtab.h"
// Unlinks the node from its owner's list (head at +4 of the owner, linked by +8) and clears the owner.
extern "C" void SceneNode__Unlink(char* n)
{
    char* o = PORT_F(char*, n, 0xc);
    char* h = PORT_F(char*, o, 4);
    if (n == h) {
        PORT_F(S32, o, 4) = PORT_F(S32, n, 8);
    } else {
        char* p = h;
        int nx = PORT_F(S32, n, 8);
        while (PORT_F(char*, p, 8) != n) p = PORT_F(char*, p, 8);
        PORT_F(S32, p, 8) = nx;
    }
    PORT_F(S32, n, 0xc) = 0;
}
