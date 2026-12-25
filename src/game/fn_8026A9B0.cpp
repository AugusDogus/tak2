#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_804057A8;
char* fn_8026A61C(void* o);
int fn_8026849C(void* p);
int VoiceHandle__Destroy(void* o, int flags);
}
// Recycles the object: releases its entry, notifies, and links it at the head of the free list.
extern "C" void VoiceHandle__Free(char* o)
{
    if (o) {
        if (fn_8026A61C(o)) fn_8026849C(fn_8026A61C(o));
        char* g = lbl_804057A8;
        VoiceHandle__Destroy(o, 2);
        PORT_F(S32, o, 0) = PORT_F(S32, g, 0);
        PORT_F(char*, g, 0) = o;
    }
}
