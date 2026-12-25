#include "port/types.h"
extern "C" { extern char BaseMenu__vtable[]; void BaseMenu__DestroyChildren(void* o); void fn_802D6604(void* o, int a); void EzNode__dtor(void* o, int a); }
struct IB { char d[8]; virtual ~IB(); };
struct Sub { char d[0x6c]; ~Sub() { fn_802D6604(this, 2); } };
struct O { char d0[0x10]; GP(char) vt; char pad[4]; IB items[8]; Sub sub; ~O() { vt = BaseMenu__vtable; BaseMenu__DestroyChildren(this); } };
extern "C" void BaseMenu__Destroy(O* o, int a) { o->~O(); EzNode__dtor(o, a); }
