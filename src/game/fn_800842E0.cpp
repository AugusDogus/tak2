#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3i { S32 x, y, z; };
struct Mtx9 { F32 m[9]; Mtx9& operator=(const Mtx9& o) { m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8]; return *this; } };
struct Obj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Restart(); virtual void w18(); virtual void w19(); virtual void Refresh(); };
// Set orientation, position, velocity and spin, then restart the object.
extern "C" void fn_800842E0(char* o, Mtx9* m, V3i* p, V3i* v, V3i* w)
{
    F(Mtx9, o, 0x40) = *m;
    F(V3i, o, 0x34) = *p;
    F(V3i, o, 0x64) = *v;
    F(V3i, o, 0x70) = *w;
    ((Obj*)o)->Restart();
    ((Obj*)o)->Refresh();
}
