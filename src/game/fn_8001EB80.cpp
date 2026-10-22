#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

}
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual void v1();
    virtual void Stop();    // +0x18
};

// Script (track): stop it.
extern "C" void fn_8001EB80(char* a, void* b) {
    Track* t = (Track*)fn_802AB650(a, b);
    if (t) t->Stop();
}
