#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];

char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801CC020(char* reg, const char* name, int kind);
void fn_802AB5A4(void* o, int ch, float v);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Pushes the three floats of the registry object named by the name argument (-1, -1, -1 when absent).
extern "C" void fn_801E0604(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* p = fn_801CC020(lbl_803D53E4, name, 0);
    if (p) {
        fn_802AB5A4(o, ch, PORT_F(F32, p, 0));
        fn_802AB5A4(o, ch, PORT_F(F32, p, 4));
        fn_802AB5A4(o, ch, PORT_F(F32, p, 8));
    } else {
        fn_802AB564(o, ch, -1);
        fn_802AB564(o, ch, -1);
        fn_802AB564(o, ch, -1);
    }
    if (own && name) fn_801BBA44(name);
}
