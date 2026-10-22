#include "port/types.h"
#include "math/vec.h"
struct Seg { Vec3f a, b; };
struct Hit { Vec3f pos; char r[0x14]; };
extern "C" F32 lbl_80363CD8[];
extern "C" GP(char) lbl_80405948;
extern "C" GP(char) lbl_804060DC;
extern "C" int fn_802DD678(char*, Seg*, Hit*, int);
extern "C" int fn_802FC184(char*, Seg*, Hit*, int);
extern "C" int fn_801505CC(char* p, Vec3f* out) { Vec3f a = *(Vec3f*)(PORT_F(GP(char), p, 0) + 0x34); Vec3f b = a; float k = lbl_80363CD8[0]; a.y = a.y + k; b.y = b.y - k; Seg s; s.a = b; s.b = a; Hit h; int r = -2; if (!fn_802DD678(lbl_80405948, &s, &h, 0)) r = fn_802FC184(lbl_804060DC, &s, &h, 0); *out = h.pos; return r; }
