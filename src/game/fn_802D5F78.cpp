#include "port/types.h"
extern "C" { extern char lbl_80385A08[]; void CMenuItem_dtor(void* o, int a); void EzNode__dtor(void* o, int a); }
struct IB { char d[0x198]; virtual ~IB(); };
struct Item : IB { char rest[0x1ec - 0x19c]; };
struct Sub { char d[0x19c]; ~Sub() { CMenuItem_dtor(this, 2); } };
struct O { char d[0x10]; GP(char) vt; Sub sub; Item items[8]; ~O() { vt = lbl_80385A08; } };
extern "C" void fn_802D5F78(O* o, int a) { o->~O(); EzNode__dtor(o, a); }
