#include "port/types.h"
#include "game/vtab.h"
extern "C" { char* strcpy(char* d, const char* s); int strlen(const char* s); void StreamQueue__ExtractBaseName(void* o, int a, char* p); }
struct W { char d[0x60]; VS8(f0) VS2(f1) virtual int s10(char* p); };
struct O { GP(W) w; S32 p4; char name[1]; };
extern "C" int fn_8026022C(O* o, int a) {
    PORT_TEMP0(char, buf[0x40]);   // handed to guest code
    if (o->p4 == 0) strcpy(buf, (const char*)a);
    else {
        strcpy(buf, o->name);
        StreamQueue__ExtractBaseName(o, a, buf + strlen(buf));
    }
    return o->w->s10(buf);
}
