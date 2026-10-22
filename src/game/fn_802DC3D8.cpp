#include "port/types.h"
extern "C" { void fn_802D6D6C(void* o, int a); void fn_802CC374(void* o, int a); }
struct IB { char d[0x198]; virtual ~IB(); };
struct O { char d[0x204]; IB items[2]; ~O() {} };
extern "C" void fn_802DC3D8(char* o, int a) {
    ((O*)o)->~O();
    fn_802D6D6C(o + 0x18, 2);
    fn_802CC374(o, a);
}
