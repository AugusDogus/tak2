#include "port/types.h"
extern "C" { extern char lbl_803878D8[]; void fn_802C95DC(void* o); void fn_802D6604(void* o, int a); void fn_802CC374(void* o, int a); }
struct IB { char d[8]; virtual ~IB(); };
struct Sub { char d[0x6c]; ~Sub() { fn_802D6604(this, 2); } };
struct O { char d0[0x10]; GP(char) vt; char pad[4]; IB items[8]; Sub sub; ~O() { vt = lbl_803878D8; fn_802C95DC(this); } };
extern "C" void fn_802C9548(O* o, int a) { o->~O(); fn_802CC374(o, a); }
