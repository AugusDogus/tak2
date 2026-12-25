#include "port/types.h"
extern "C" {
extern S32 lbl_804056F8, lbl_804056FC;
extern char gEvents[];
void CEventDispatcher_Send(void* t, int id, void* rec, int a, void* p);
void CEventDispatcher_SendTo(void* t, int id, void* rec, void* o, int a);
}
struct Rec { S32 a, b, c; };
// Sends the three-word event record to the registry (with the object's list at +0x194), then to the target when one is given.
extern "C" void fn_8020B2D8(char* o, int a, int b, int c, int d)
{
    Rec r;
    r.a = a;
    r.b = b;
    r.c = c;
    CEventDispatcher_Send(gEvents, lbl_804056F8, &r, d, o + 0x194);
    if (d) CEventDispatcher_SendTo(gEvents, lbl_804056FC, &r, o, d);
}
