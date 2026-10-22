#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
extern const char lbl_8037C924[];
int fn_802AB650(void* o, int ch);
int fn_8018E650(char* d, const char* fmt, ...);   // sprintf
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801CC020(char* reg, const char* name, int kind);
void fn_802AB5A4(void* o, int ch, float v);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// As fn_801E0604 for the object named "<name><n>" (n = a channel integer).
extern "C" void fn_801E06D8(char* o, int ch)
{
    int own;
    char buf[0x80];
    char* name = fn_802AB73C(o, ch, &own);
    int n = fn_802AB650(o, ch);
    fn_8018E650(buf, lbl_8037C924, name, n);
    char* p = fn_801CC020(lbl_803D53E4, buf, 0);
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
