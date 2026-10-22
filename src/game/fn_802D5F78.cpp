#include "port/types.h"
extern "C" { extern char lbl_80385A08[]; void fn_802D2124(void* o, int a); void fn_802CC374(void* o, int a); }
struct IB { char d[0x198]; virtual ~IB(); };
struct Item : IB { char rest[0x1ec - 0x19c]; };
struct Sub { char d[0x19c]; ~Sub() { fn_802D2124(this, 2); } };
struct O { char d[0x10]; GP(char) vt; Sub sub; Item items[8]; ~O() { vt = lbl_80385A08; } };
extern "C" void fn_802D5F78(O* o, int a) { o->~O(); fn_802CC374(o, a); }
