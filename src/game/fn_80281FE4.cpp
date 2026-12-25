#include "port/types.h"
#include "game/vtab.h"
// Finds the node holding the id in the list at +4 (linked by +8).
extern "C" char* SceneNode__FindChild(char* o, int id)
{
    char* p = PORT_F(char*, o, 4);
    if (p) do {
        if (PORT_F(S32, p, 0) == id) return p;
        p = PORT_F(char*, p, 8);
    } while (p);
    return 0;
}
