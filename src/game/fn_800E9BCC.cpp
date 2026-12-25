#include "port/types.h"
#include "game/vtab.h"
struct Info { char pad[0x10]; VS4(a) virtual int F(); };
struct Key { F32 a, b, c, d, e; Key(const Key& o) { a = o.a; b = o.b; c = o.c; d = o.d; e = o.e; } };
struct Track {
    GP(Info) info;
    char pad4[0x28];
    GP(Key) keys;       // +0x2c
    Key Get(int i) { return keys[i]; }
};
// Looks up the current key; the caller ignores the copy.
extern "C" void fn_800E9BCC(Track* p)
{
    int i = p->info->F();
    if (i >= 0) p->Get(i);
}
