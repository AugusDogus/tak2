#include "port/types.h"
extern "C" {
extern char gDataPath[];
extern const char lbl_8037C8B8[];
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* strcpy(char* d, const char* s);   // strcpy
int LoadContext__SetBasePath(void* g, const char* path);
int strlen(const char* s);              // strlen
int fn_8023B764(void* g, char* a, char* b, char* c, int v, int z, int w);
void fn_8023B708(void* g, char* b, char* c, int v, int z, int w);
void free(void* p);                   // free
}
// Plays the effect described by the channel's three name arguments (x, y and an optional z) from the global search path, restoring the path afterwards.
extern "C" void Actor__LoadMotion(char* o, int ch)
{
    char old[0x100];
    int ownX;
    int ownY;
    int ownZ;
    int v = ts_PopInt(o, ch);
    char* x = ts_PopString(o, ch, &ownX);
    char* y = ts_PopString(o, ch, &ownY);
    char* z = ts_PopString(o, ch, &ownZ);
    void* g = PORT_F(void*, o, 0xc8);
    strcpy(old, PORT_F(char*, gDataPath, 0));
    LoadContext__SetBasePath(gDataPath, lbl_8037C8B8);
    if (z && strlen(z)) fn_8023B764(g, z, y, x, v & 0xffff, 0, 0xffff);
    else fn_8023B708(g, y, x, v & 0xffff, 0, 0xffff);
    LoadContext__SetBasePath(gDataPath, old);
    if (ownX) free(x);
    if (ownY) free(y);
    if (ownZ) free(z);
}
