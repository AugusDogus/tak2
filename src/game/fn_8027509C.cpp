#include "port/types.h"
struct O { GP(void) a; GP(void) b; };
extern "C" {
void* dblFindSection(int, int, int, int);
void* dblGetItem(void*, int);
}
extern "C" void Database__ResolveRootObject(O* o, int a, int b)
{
    void* r = dblFindSection(0x62, b, a, 0);
    if (r) {
        o->b = dblGetItem(r, 0);
        o->a = 0;
        return;
    }
    o->a = dblFindSection(0x21, b, a, 0);
    if (!o->a) {
        o->a = dblFindSection(0x20, b, a, 0);
        if (!o->a) {
            o->a = dblFindSection(0x27, b, a, 0);
            if (!o->a) {
                r = dblFindSection(0x22, b, a, 0);
                if (!r) r = dblFindSection(0x23, b, a, 0);
                if (!r) r = dblFindSection(0x28, b, a, 0);
                if (r) o->a = dblGetItem(r, 0);
            }
        }
    }
    o->b = 0;
}
