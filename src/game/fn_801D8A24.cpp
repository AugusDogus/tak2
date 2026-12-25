#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
char* fn_8027606C(char* blk);   // r3 = the block at +0x80 just loaded for the test (protoscan 2026-10-07)
int TextureAnim__CreateForSet(int v);
void TextureAnim__RefreshUvFlag(char* p);
}
// As Actor__UVTextureScroll on the entry of the channel.
extern "C" void Actor__UVTextureScrollActor(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    if (PORT_F(S32, PORT_F(GP(char), e, 0x80), 0x90) == 0) {
        char* t = fn_8027606C(PORT_F(GP(char), e, 0x80));
        char* blk = PORT_F(GP(char), e, 0x80);
        PORT_F(S32, blk, 0x90) = TextureAnim__CreateForSet(PORT_F(S32, t, 0x64));
    }
    char* ob = PORT_F(GP(char), PORT_F(GP(char), e, 0x80), 0x90);
    PORT_F(F32, ob, 0x24) = b;
    TextureAnim__RefreshUvFlag(ob);
    char* t1 = PORT_F(GP(char), PORT_F(GP(char), e, 0x80), 0x90); ob = t1;
    PORT_F(F32, ob, 0x28) = a;
    TextureAnim__RefreshUvFlag(ob);
}
