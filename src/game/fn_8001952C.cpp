#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern char lbl_80346790[];             // "thwarkChargeEmitterHandle"
void* AvatarGetScriptVarInt(void*, const char*, int);
int fn_80287308(void*);
void CActor_SetAnimScriptVarInt(void*, const char*, int, int);
void fn_80115318(void*, int);
}

// Script (object, v): for v == 0, restart the object's thwark charge emitter if it has one;
// then fn_80115318(object, v).
extern "C" void Avatar__SetAnim2ThwarkState(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    if (!v) {
        void* e = AvatarGetScriptVarInt(o, lbl_80346790, 0);
        if (e) {
            fn_80287308(e);
            CActor_SetAnimScriptVarInt(o, lbl_80346790, 0, 0);
        }
    }
    fn_80115318(o, v);
}
