#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* a, int b, int c);
void fn_8023D8C4(char* p, int v);
}
// Looks up the object and passes it the channel value.
extern "C" void Actor__EnablePointLighting(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    fn_8023D8C4(ts_PopActor(o, ch, 0), v);
}
