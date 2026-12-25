#include "port/types.h"
struct O { char pad[0x1a4]; S32 i1a4; S32 i1a8; char sub[0x19c]; char sub2[1]; };
extern "C" {
void fn_802D24E4(void*, int, int, int, int, int);
void CTextItem_SetText(void*, int);
}
extern "C" void fn_802C81E4(O* o, int a, int b, int c, int d) {
fn_802D24E4(o->sub, b, c, 0, 1, 1); CTextItem_SetText(o->sub2, a); o->i1a4 = c; o->i1a8 = d; }
