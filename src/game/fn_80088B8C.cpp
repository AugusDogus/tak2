#include "port/types.h"
struct Cmd { GP(char) name; GFN(void, fn, ()); };
extern "C" {
extern Cmd lbl_803A0248[];
int fn_80190C20(const char*, const char*);
}
// Run the debug command with this name (7-entry table); 1 when found.
extern "C" int fn_80088B8C(const char* name)
{
    Cmd* hit = 0;
    Cmd* c = lbl_803A0248;
    Cmd* end = c + 7;
    for (; (int)c < (int)end; c++)
        if (fn_80190C20(c->name, name) == 0) {
            hit = c;
            break;
        }
    int r;
    if (hit) {
        hit->fn();
        r = 1;
    } else
        r = 0;
    return r;
}
