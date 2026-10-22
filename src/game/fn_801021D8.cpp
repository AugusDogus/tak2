#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F24C[]; extern "C" F32 lbl_8035F250[]; extern "C" GP(char) lbl_8040572C;
extern "C" void fn_801027C8(char*, int); extern "C" void fn_80102520(char*); extern "C" void fn_80102AF0(char*); extern "C" void fn_801035FC(char*); extern "C" void fn_80102E90(char*); extern "C" void fn_80103DB4(char*); extern "C" void fn_80104A24(char*); extern "C" void fn_80104BA8(char*); extern "C" void fn_801023F8(char*);
extern "C" Vec3f fn_80215160(char*, Vec3f*); extern "C" void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, int);
extern "C" void fn_801021D8(char* p, int a) { ((Vec3f*)(p + 0xe0))->Set(lbl_8035F24C[0], lbl_8035F250[0], lbl_8035F24C[0]); switch (PORT_F(S32, p, 0x18)) { case 1: fn_801027C8(p, a); break; case 2: fn_80102520(p); break; case 3: fn_80102AF0(p); break; case 4: fn_801035FC(p); break; case 5: fn_80102E90(p); break; case 6: fn_80103DB4(p); break; case 7: fn_80104A24(p); break; case 8: fn_80104BA8(p); break; case 0: default: fn_801023F8(p); break; } Vec3f* v = (Vec3f*)(p + 0x2c); fn_80215160(lbl_8040572C, v); fn_8021428C(v, (Vec3f*)(p + 0x20), (Vec3f*)(p + 0xe0), a); }
