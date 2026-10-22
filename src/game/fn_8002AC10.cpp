#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
char* fn_8021467C(void*, int);           // camera mode object by id

}

// Script: push the camera's current mode value +0x14.
extern "C" void fn_8002AC10(char* a, void* b) {
    fn_802AB5A4(a, b, F(float, F(char*, lbl_8040572C, 0x80), 0x14));
}
