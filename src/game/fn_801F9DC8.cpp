#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037CDF8[];
extern F32 lbl_8037CDFC[];
void* memset(void* p, int c, unsigned n);
void fn_801FCC98(void* t);
}
static inline float Z(Vec3f v) { return v.z; }
// Constructor: stores the owner, clears the slots and computes the initial extents from the owner's position and extents.
extern "C" char* fn_801F9DC8(char* t, char* owner)
{
    PORT_F(char*, t, 0) = owner;
    PORT_F(S32, t, 0xc) = 0;
    PORT_F(S32, t, 8) = 0;
    memset(t + 0x3c, 0, 8);
    fn_801FCC98(t);
    char* p = PORT_F(char*, t, 0);
    float len = (PORT_F(F32, p, 0x148) * PORT_F(F32, p, 0x148) + PORT_F(F32, p, 0x150) * PORT_F(F32, p, 0x150));
    len = fn_8018CF54(len);
    char* q = t + 0x70;
    PORT_F(F32, t, 0x70) = lbl_8037CDFC[0];
    PORT_F(F32, q, 8) = len + Z(PORT_F(Vec3f, owner, 0x288)) + lbl_8037CDF8[0];
    PORT_F(F32, q, 4) = lbl_8037CDFC[0];
    return t;
}
