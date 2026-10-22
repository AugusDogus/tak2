#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct O { char pad[0x14]; VS3(a) virtual float F(Vec3f*); };
struct W { char pad[4]; virtual void G(F32*); };
extern "C" F32 lbl_80365048[];
extern "C" char lbl_8035D6FC[];
extern "C" char* fn_8026C034(char*);
extern "C" O* fn_8026C3A4(char*, char*, int);
extern "C" void fn_8026BB30(O*, int);
extern "C" void fn_80166DB4(char* p) { F32 r = lbl_80365048[0]; char* m = fn_8026C034(p); if (m) { O* o = fn_8026C3A4(m, lbl_8035D6FC, -1); if (o) { fn_8026BB30(o, 1); Vec3f v = *(Vec3f*)(PORT_F(GP(char), p, 0) + 0x34); r = o->F(&v); } } PORT_F(GP(W), PORT_F(GP(char), p, 0), 0x3f4)->G(&r); }
