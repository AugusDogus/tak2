#include "port/types.h"
extern "C" { extern F32 lbl_8037CAA4[]; }
// Reads the next float from the cursor (FLT_MAX when the cursor is null).
extern "C" float Attr_ReadFloat(char* o)
{
    F32* p = PORT_F(F32*, o, 0);
    if (p) {
        float v = *p;
        PORT_F(F32*, o, 0) = p + 1;
        return v;
    }
    return lbl_8037CAA4[0];
}
