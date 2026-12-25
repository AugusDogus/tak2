#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void TextureMgr__FreeRenderTarget(int a, int b);
void fn_8028BBF4(int a);
void fn_8028BA24(int a);
}
extern "C" void ShadowMgr__ReleaseLightSlot(char* o, int i)
{
    int off = i * 4;
    char* p1 = o + 0x7c;
    int v1 = PORT_F(S32, p1, off);
    if (v1) {
        TextureMgr__FreeRenderTarget(0, v1);
        PORT_F(S32, p1, off) = 0;
    }
    char* p2 = o + 0x1c;
    int v2 = PORT_F(S32, p2, off);
    if (v2) {
        fn_8028BBF4(v2);
        PORT_F(S32, p2, off) = 0;
    }
    char* p3 = o + 0x5c;
    int v3 = PORT_F(S32, p3, off);
    if (v3) {
        fn_8028BA24(v3);
        PORT_F(S32, p3, off) = 0;
    }
    char* p4 = o + 0x6c;
    int v4 = PORT_F(S32, p4, off);
    if (v4) {
        fn_8028BA24(v4);
        PORT_F(S32, p4, off) = 0;
    }
}
