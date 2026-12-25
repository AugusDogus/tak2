#include "port/types.h"
#include "game/vtab.h"
extern "C" int strcasecmp(const char* a, const char* b);   // strcmp
// Binary search of the name in the sorted table (0x14-byte records at +0x1c of the object at +8); -1 when absent.
extern "C" int SoundBank__FindSoundIndex(char* o, const char* name)
{
    int lo = 0;
    int hi = PORT_F(S32, PORT_F(char*, o, 8), 0x10) - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = strcasecmp(name, PORT_F(char*, PORT_F(char*, PORT_F(char*, o, 8), 0x1c) + mid * 0x14, 0));
        if (c < 0) hi = mid - 1;
        else if (c > 0) lo = mid + 1;
        else return mid;
    }
    return -1;
}
