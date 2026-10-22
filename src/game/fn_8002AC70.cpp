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

void fn_80104B84(void*, void*);
}

// Script (object): fn_80104B84(camera 0 mode 13, object).
extern "C" void fn_8002AC70(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_80104B84(fn_8021467C(lbl_8040572C + 0x70, 0xd), o);
}
