#include "port/types.h"
struct PathStack { GP(char) cur; GP(char) prev; GP(char) prev2; };
// Pop: free cur and shift the saved paths up. Returns 1.
extern "C" int LoadContext__PopPath(PathStack* s)
{
    if (s->cur) delete[] s->cur;
    char* a = s->prev;
    char* b = s->prev2;
    s->cur = a;
    s->prev = b;
    s->prev2 = 0;
    return 1;
}
