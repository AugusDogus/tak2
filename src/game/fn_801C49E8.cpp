#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" double fn_8018F6F8(const char*);   // atof
// Parse a float into the variable's target through its setter (read-only variables refuse).
extern "C" int fn_801C49E8(char* v, const char* s)
{
    if (F(S32, v, 0) & 1) return 0;
    if (F(S32, v, 0x48)) {
        float x = fn_8018F6F8(s);
        *F(GP(F32), v, 0x40) = PORT_FNAT(float, (int, float), v, 0x50)(F(S32, v, 0x4c), x);
    } else
        *F(GP(F32), v, 0x40) = PORT_FNAT(float, (float), v, 0x50)(fn_8018F6F8(s));
    return 1;
}
