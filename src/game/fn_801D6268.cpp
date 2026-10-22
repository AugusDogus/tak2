#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
extern const char lbl_8037C8B8[];
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_80190DEC(char* d, const char* s);   // strcpy
void fn_801CB128(void* g, const char* path);
int fn_80190E70(const char* s);              // strlen
void fn_8023B764(void* g, char* a, char* b, char* c, int v, int z, int w);
void fn_8023B708(void* g, char* b, char* c, int v, int z, int w);
void fn_8030C5F4(void* p);                   // free
}
// Plays the effect described by the channel's three name arguments (x, y and an optional z) from the global search path, restoring the path afterwards.
extern "C" void fn_801D6268(char* o, int ch)
{
    char old[0x100];
    int ownX;
    int ownY;
    int ownZ;
    int v = fn_802AB650(o, ch);
    char* x = fn_802AB73C(o, ch, &ownX);
    char* y = fn_802AB73C(o, ch, &ownY);
    char* z = fn_802AB73C(o, ch, &ownZ);
    void* g = PORT_F(void*, o, 0xc8);
    fn_80190DEC(old, PORT_F(char*, lbl_803D53E4, 0));
    fn_801CB128(lbl_803D53E4, lbl_8037C8B8);
    if (z && fn_80190E70(z)) fn_8023B764(g, z, y, x, v & 0xffff, 0, 0xffff);
    else fn_8023B708(g, y, x, v & 0xffff, 0, 0xffff);
    fn_801CB128(lbl_803D53E4, old);
    if (ownX) fn_8030C5F4(x);
    if (ownY) fn_8030C5F4(y);
    if (ownZ) fn_8030C5F4(z);
}
