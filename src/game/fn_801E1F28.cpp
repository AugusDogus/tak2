#include "port/types.h"
extern "C" {
extern char lbl_8037CAB4[];
char* Attr_ReadString(char* o, const char* a, const char* b);
}
// Reads the string at the cursor when one is set.
extern "C" char* fn_801E1F28(char* o)
{
    if (PORT_F(S32, o, 0)) return Attr_ReadString(o, lbl_8037CAB4, lbl_8037CAB4);
    return 0;
}
