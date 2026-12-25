#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D617C[];
extern char gEvents[];
void fn_80278990(char*, char*);
void CEventDispatcher_SendTo(char*, int, int, char*, int);
}
// Free the sound emitter and, unless silent, post message 0x3013c with the owner.
extern "C" void fn_8007C150(char* o, void* a, void* b, int silent)
{
    if (F(char*, o, 0x420)) {
        fn_80278990(lbl_803D617C, F(char*, o, 0x420));
        if (F(char*, o, 0x420)) delete F(char*, o, 0x420);
        F(char*, o, 0x420) = 0;
    }
    if (silent == 0) CEventDispatcher_SendTo(gEvents, 0x3013c, 0, o, F(int, o, 0x374));
}
