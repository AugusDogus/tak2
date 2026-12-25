#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int AnimScript__LoadThread(void* o, int which, char* name, int kind, int z);
void ts_StartScript(void* o, int which, int v, int z);
void ts_Advance(void* o, int which, int z);
void free(void* p);   // free
}
// Starts the entry named by the channel's name argument on slot a; sets its value b when b is not 0xffff.
extern "C" void Actor__LoadAnimScript(char* o, int ch)
{
    int own;
    int a = ts_PopInt(o, ch);
    int b = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    AnimScript__LoadThread(o, a, name, 0x26, 1);
    if (b != 0xffff) {
        ts_StartScript(o, a, b & 0xffff, 1);
        ts_Advance(o, a, 1);
    }
    if (own) free(name);
}
