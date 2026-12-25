#include "port/types.h"
extern "C" int strcasecmp(char* a, const char* b);   // a string (was int: a truncated pointer on the host; 2026-10-07)
struct T { char pad[0xc]; S32 n; char pad2[8]; GP(char) p18; };
struct O { char pad[8]; GP(T) t; };
extern "C" int SoundBank__FindAliasIndex(O* o, char* key) {
    int lo = 0;
    int hi = o->t->n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = strcasecmp(key, (const char*)*(S32*)((char*)(mid * 0x14) + (int)o->t->p18));
        if (c < 0) hi = mid - 1;
        else if (c > 0) lo = mid + 1;
        else return mid;
    }
    return -1;
}
