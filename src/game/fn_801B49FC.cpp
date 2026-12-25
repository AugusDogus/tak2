#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0x10]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Count(); };
struct E { S32 a, b, c; };
extern "C" E* SurfSurf__GetPairCell(char* p) {
    int n = F(Obj*, p, 0)->Count();
    E* r;
    if (n < 0) r = 0;
    else {
        int off = n * 12;
        r = F(E*, p, 0x2c);
        r = (E*)((unsigned)r + off);
    }
    return r;
}
