#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8026FF48(char*, char*, char*);
extern "C" Vec3f fn_8026FCB8(char*);
extern "C" void fn_80307B48(char* p, char* o) { char* c = o + 0x60; fn_8026FF48(p + 0x14, c, o + 0x10); Vec3f v = fn_8026FCB8(c); PORT_F(Vec3f, o, 0x50) = v; v = PORT_F(Vec3f, o, 0x50) - *(Vec3f*)c; PORT_F(F32, o, 0x5c) = v.Length(); }
