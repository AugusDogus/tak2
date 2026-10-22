#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C938[];
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
float fn_802AB6B8(void* o, int ch);
void fn_8023B958(char* g, char* name, unsigned char* out);
void fn_80208F18(char* e, char* g, float f, int b);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the entry's target point (+0x3c4) from three channel floats and starts it for the named item of the owner's block.
extern "C" void fn_801D8848(char* o, int ch)
{
    int own;
    unsigned char flag;
    char* g = PORT_F(char*, o, 0xc8);
    char* e = fn_801D5FBC(o, ch, 0);
    char* name = fn_802AB73C(o, ch, &own);
    float x = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float z = fn_802AB6B8(o, ch);
    Vec3f v;
    Vec3f* pv = &v;
    v.x = x;
    pv->z = z;
    pv->y = y;
    fn_8023B958(g, name, &flag);
    PORT_F(Vec3f, e, 0x3c4) = v;
    fn_80208F18(e, g, lbl_8037C938[0], flag);
    if (own && name) fn_801BBA44(name);
}
