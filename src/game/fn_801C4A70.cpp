#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_8037A924[];              // float format
int sprintf(char*, const char*, ...);   // sprintf
}
// Format the variable's float value through its getter (write-only variables refuse).
extern "C" char* VarRealUnit__GetAsString(char* v, char* buf)
{
    if (F(S32, v, 0) & 2) return 0;
    if (F(S32, v, 0x48))
        sprintf(buf, lbl_8037A924, PORT_FNAT(float, (int, float), v, 0x54)(F(S32, v, 0x4c), *F(GP(F32), v, 0x40)));
    else
        sprintf(buf, lbl_8037A924, PORT_FNAT(float, (float), v, 0x54)(*F(GP(F32), v, 0x40)));
    return buf;
}
