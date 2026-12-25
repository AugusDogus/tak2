#include "port/types.h"
extern "C" { void CTextItem_dtor(void* o, int a); void EzNode__dtor(void* o, int a); }
struct IB { char d[0x198]; virtual ~IB(); };
struct O { char d[0x204]; IB items[2]; ~O() {} };
extern "C" void fn_802DC3D8(char* o, int a) {
    ((O*)o)->~O();
    CTextItem_dtor(o + 0x18, 2);
    EzNode__dtor(o, a);
}
