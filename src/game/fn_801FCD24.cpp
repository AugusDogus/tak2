#include "port/types.h"
extern "C" int fn_802A5D44(int h);
struct Blk { S32 w[41]; };   // 0xa4 bytes
// Saves (dir != 0: object -> record, replacing the two handles by their ids at +0x108) or restores (record -> object, mapping the ids back to handles).
extern "C" void fn_801FCD24(char* o, char* r, int dir)
{
    if (dir) {
        *(Blk*)r = *(Blk*)o;
        PORT_F(S32, r, 0) = PORT_F(S32, PORT_F(char*, o, 0), 0x108);
        char* h = PORT_F(char*, o, 8);
        if (h) PORT_F(S32, r, 8) = PORT_F(S32, h, 0x108);
    } else {
        *(Blk*)o = *(Blk*)r;
        PORT_F(S32, o, 0) = fn_802A5D44(PORT_F(S32, o, 0));
        PORT_F(S32, o, 8) = fn_802A5D44(PORT_F(S32, o, 8));
    }
}
