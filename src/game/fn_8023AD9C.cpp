#include "port/types.h"
extern "C" {
int fn_8023D6B0(void* o, void* p);
void SceneMgr__DetachInstance(void* a, int b);
int RenderInstance__FreeInstanceData(void* p);
void SecondaryModelSet__Destroy(void* c, int v);
}
// Tears down the owner (+0x80) and the controller (+0xa4).
extern "C" void fn_8023AD9C(char* o)
{
    fn_8023D6B0(o, PORT_F(char*, o, 0x80));
    char* p = PORT_F(char*, o, 0x80);
    if (p && !PORT_F(S32, o, 0xa4)) {
        SceneMgr__DetachInstance(p, 0);
        RenderInstance__FreeInstanceData(PORT_F(char*, o, 0x80));
    }
    if (PORT_F(S32, o, 0xa4)) SecondaryModelSet__Destroy(PORT_F(char*, o, 0xa4), 3);
    PORT_F(S32, o, 0xa4) = 0;
}
