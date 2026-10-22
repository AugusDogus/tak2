#include "port/types.h"
extern "C" { extern char lbl_80388958[]; void fn_802D2124(void* o, int a); }
struct IB { char d[0x198]; virtual ~IB(); };
struct Item : IB { char rest[0x1ec - 0x19c]; };
struct O { char d[0x198]; GP(char) vt; GP(Item) items; ~O() { vt = lbl_80388958; delete[] items; } };
extern "C" void fn_802D91A4(O* o, int a) { o->~O(); fn_802D2124(o, a); }
