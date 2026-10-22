#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D617C[];
void fn_80278990(char*, char*);
}
// Unregister and free the object's sound emitter.
extern "C" void fn_8007C0F8(char* o)
{
    if (F(char*, o, 0x420)) {
        fn_80278990(lbl_803D617C, F(char*, o, 0x420));
        if (F(char*, o, 0x420)) delete F(char*, o, 0x420);
        F(char*, o, 0x420) = 0;
    }
}
