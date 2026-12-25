#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopInt(void* o, int ch);
char* fn_8027606C(void*);
int TextureAnim__CreateForSet(int v);
void TextureAnim__RefreshUvFlag(char* p);
}
// Sets the two floats (+0x24, +0x28) of the sub-object (+0x90) of the object in the channel, creating it on first use.
extern "C" void Instance__UVTextureScroll(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    char* h = ts_PopInt(o, ch);
    if (PORT_F(S32, h, 0x90) == 0) {
        char* t = fn_8027606C(h);
        PORT_F(S32, h, 0x90) = TextureAnim__CreateForSet(PORT_F(S32, t, 0x64));
    }
    char* ob = PORT_F(GP(char), h, 0x90);
    PORT_F(F32, ob, 0x24) = b;
    TextureAnim__RefreshUvFlag(ob);
    char* t1 = PORT_F(GP(char), h, 0x90); ob = t1;
    PORT_F(F32, ob, 0x28) = a;
    TextureAnim__RefreshUvFlag(ob);
}
