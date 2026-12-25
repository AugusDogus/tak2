#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" double atof(const char*);   // atof
// Parse a float into the variable's target through its setter (read-only variables refuse).
extern "C" int VarRealUnit__SetFromString(char* v, const char* s)
{
    if (F(S32, v, 0) & 1) return 0;
    if (F(S32, v, 0x48)) {
        float x = atof(s);
        *F(GP(F32), v, 0x40) = PORT_FNAT(float, (int, float), v, 0x50)(F(S32, v, 0x4c), x);
    } else
        *F(GP(F32), v, 0x40) = PORT_FNAT(float, (float), v, 0x50)(atof(s));
    return 1;
}
