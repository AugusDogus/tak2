#include "math/vec.h"
struct Row { F32 x, y, z, w; Vec3f V() const { return Vec3f(x, y, z); } };
struct M { Row r[4]; };
struct O { char pad[0x10]; M m; };
extern "C" Vec3f fn_80171170(GP(O)* pp) { Vec3f t; t = (*pp)->m.r[3].V(); return t; }
