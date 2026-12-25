#include "port/types.h"
extern "C" {
void SceneMgr__DetachInstance(void* a, int b);
int fn_8029AEA0(void* a, int b, int c);
void ShadowMgr__ReplaceInstance(void* a, void* b);
}
// Replaces the owner (+0x80); returns the previous one.
extern "C" char* fn_8023AEF8(char* o, char* n)
{
    SceneMgr__DetachInstance(PORT_F(char*, o, 0x80), 0);
    char* old = PORT_F(char*, o, 0x80);
    PORT_F(char*, o, 0x80) = n;
    fn_8029AEA0(n, 0, 0);
    ShadowMgr__ReplaceInstance(old, n);
    return old;
}
