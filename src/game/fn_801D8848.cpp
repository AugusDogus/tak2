#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C938[];
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
float ts_PopFloat(void* o, int ch);
int CActor_GetBoneMatrix(char* g, char* name, unsigned char* out);
void fn_80208F18(char* e, char* g, int b, float f);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the entry's target point (+0x3c4) from three channel floats and starts it for the named item of the owner's block.
extern "C" void Actor__DirectionalAttachActor(char* o, int ch)
{
    int own;
    unsigned char flag;
    char* g = PORT_F(char*, o, 0xc8);
    char* e = ts_PopActor(o, ch, 0);
    char* name = ts_PopString(o, ch, &own);
    float x = ts_PopFloat(o, ch);
    float y = ts_PopFloat(o, ch);
    float z = ts_PopFloat(o, ch);
    Vec3f v;
    Vec3f* pv = &v;
    v.x = x;
    pv->z = z;
    pv->y = y;
    CActor_GetBoneMatrix(g, name, &flag);
    PORT_F(Vec3f, e, 0x3c4) = v;
    fn_80208F18(e, g, flag, lbl_8037C938[0]);
    if (own && name) Heap_DeleteArray(name);
}
