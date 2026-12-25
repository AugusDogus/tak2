#include "port/types.h"
extern "C" void TableSet__ClearAll(void* o);
// Reset: base reset, then clear the list head and tail.
extern "C" void fn_801CE640(char* o)
{
    TableSet__ClearAll(o);
    PORT_F(S32, o, 4) = 0;
    PORT_F(S32, o, 0) = 0;
}
