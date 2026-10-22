#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* a, int b, int c);
void fn_8023D8C4(char* p, int v);
}
// Looks up the object and passes it the channel value.
extern "C" void fn_801E1568(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    fn_8023D8C4(fn_801D5FBC(o, ch, 0), v);
}
