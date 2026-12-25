#include "math/vec.h"
struct M { F32 m[12]; F32 x, y, z, w; Vec3f Pos() const { return Vec3f(x, y, z); } };
struct O { char pad[0x10]; M m; };
extern "C" void fn_8026F918(O* o, Vec3f* out) { *out = o->m.Pos(); }
