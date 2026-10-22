#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA24[];
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AF10C(int tbl, S32* out, char* name);
int fn_80286054(char* n2, char* e, int item, float f1, float f2);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates an object from two names: the first selects an item of the entry's table, the second names the object; the handle goes to the channel.
extern "C" void fn_801DF968(char* o, int ch)
{
    int own1;
    int own2;
    int item;
    char* e = fn_801D5FBC(o, ch, 0);
    char* n1 = fn_802AB73C(o, ch, &own1);
    char* n2 = fn_802AB73C(o, ch, &own2);
    fn_802AF10C(PORT_F(S32, PORT_F(char*, e, 0x80), 0xc), &item, n1);
    int h = fn_80286054(n2, e, item, lbl_8037CA24[0], lbl_8037CA24[0]);
    fn_802AB564(o, ch, h);
    if (own2 && n2) fn_801BBA44(n2);
    if (own1 && n1) fn_801BBA44(n1);
}
