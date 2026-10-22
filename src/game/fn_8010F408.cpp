#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Msg { Vec3f v; S32 a; F32 f; S32 b; };
struct V {
    char pad[0x4];
    virtual void Send(Msg*);
};
extern "C" void fn_8010F408(char* p, const Vec3f& v, float f) {
    Msg m;
    m.v = v;
    m.a = 0x3;
    m.f = f;
    m.b = 0;
    F(V*, p, 0x3e4)->Send(&m);
}
