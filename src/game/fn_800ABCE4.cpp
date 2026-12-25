#include "port/types.h"
#include "math/vec.h"
struct M { S32 v, m; };
extern "C" M kClass_Protagonist[];
extern "C" int Contact__GetPlane(int, Vec3f*, Vec3f*);
extern "C" void fn_800AB214(char*, char*, Vec3f*, int);
extern "C" void fn_800ABCE4(char* p, char* q, int r) { if (PORT_F(S32, p, 0x520) && (PORT_F(S32, q, 0) & kClass_Protagonist[0].m) == kClass_Protagonist[0].v) { PORT_TEMP0(Vec3f, a); PORT_TEMP0(Vec3f, b); if (Contact__GetPlane(r, &a, &b)) fn_800AB214(p, q, &b, 0); } }
