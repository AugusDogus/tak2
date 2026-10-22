#include "port/types.h"
extern "C" {
extern F32 lbl_8037C94C[];
extern char lbl_803D53E4[];
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AF10C(int tbl, GP(char)* out, char* name);
S32* fn_801CB92C(void* reg, char* name, int a, int b);
int fn_80285C44(int reg, char* g, char* item, float f1, float f2, F32* v);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Creates an object from two names and a float: the first name selects an item, the second a registry entry; the handle goes to the channel.
extern "C" void fn_801D8F00(char* o, int ch)
{
    int own;
    char* item;
    float a = fn_802AB6B8(o, ch);
    char* n1 = fn_802AB73C(o, ch, &own);
    V3 v;
    V3* pv = &v;
    char* n2 = fn_802AB73C(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    float k = lbl_8037C94C[0];
    v.x = k;
    pv->y = k;
    pv->z = k;
    fn_802AF10C(PORT_F(S32, PORT_F(char*, g, 0x80), 0xc), &item, n1);
    S32* r = fn_801CB92C(lbl_803D53E4, n2, 0, 0);
    int h = fn_80285C44(*r, g, item, a, k, &v.x);
    fn_802AB564(o, ch, h);
    if (own) {
        if (n2) fn_801BBA44(n2);
        if (n1) fn_801BBA44(n1);
    }
}
