#include "port/types.h"
#include "game/vtab.h"
extern "C" { char* fn_80190DEC(char* d, const char* s); int fn_80190E70(const char* s); void fn_80260AC8(void* o, int a, char* p); }
struct W { char d[0x60]; VS8(f0) VS2(f1) virtual int s10(char* p); };
struct O { GP(W) w; S32 p4; char name[1]; };
extern "C" int fn_8026022C(O* o, int a) {
    PORT_TEMP0(char, buf[0x40]);   // handed to guest code
    if (o->p4 == 0) fn_80190DEC(buf, (const char*)a);
    else {
        fn_80190DEC(buf, o->name);
        fn_80260AC8(o, a, buf + fn_80190E70(buf));
    }
    return o->w->s10(buf);
}
