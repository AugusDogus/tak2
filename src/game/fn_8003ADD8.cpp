#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* fn_80033B20(void*);               // record constructor (0x220 bytes)
void fn_80033BBC(char*, int);           // reset record
}
static inline bool IsFree(char* r) {
    bool b = true;
    if (!(F(U32, r, 0x130) & 0x200)) b = false;
    return b;
}

// Take a free command record from the pool of five (reset, keeping its buffer), or allocate
// a new one.
extern "C" char* fn_8003ADD8(char* p) {
    int i;
    for (i = 0; i < 5; i++)
        if (IsFree((&F(GP(char), p, 0xfc))[i])) break;
    if (i != 5) {
        GP(char)* rec = &F(GP(char), p, 0xfc);
        F(U32, rec[i], 0x130) &= ~0x200;
        fn_80033BBC(rec[i], 0);
        return rec[i];
    }
    return (char*)fn_80033B20(::operator new(0x220));
}
