#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
char* fn_8021467C(void*, int);           // camera mode object by id

}

// Script (value): the camera's current mode value +0x14.
extern "C" void fn_8002AC3C(char* a, void* b) {
    char* m = F(char*, lbl_8040572C, 0x80);
    F(float, m, 0x14) = fn_802AB6B8(a, b);
}
