#include "port/types.h"
struct Rec;
struct Batch { char pad[0x28]; GP(char) tex; GP(Rec) set; };
extern "C" {
extern Batch lbl_803D6F84;
extern char lbl_803831D4[];              // "1000"
char* fn_80274F60(int, const char*, Rec*, int);   // find entry
}
// Select the sprite texture set; 0 when it has no textures.
extern "C" int fn_8029F1D4(Rec* set)
{
    Batch* b = &lbl_803D6F84;
    if (b->set == set) return 1;
    char* t = fn_80274F60(0x82, lbl_803831D4, set, 0);
    if (!t) t = fn_80274F60(0x86, lbl_803831D4, set, 0);
    b->tex = t;
    b->set = set;
    int r = 1;
    if (!t) r = 0;
    return r;
}
