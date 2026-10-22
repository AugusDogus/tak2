#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;              // globals (+0x54a0 = music/sound manager)
extern GP(char) lbl_8040572C;
char* fn_802AB73C(void*, void*, S32*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8003AEE4(void*, const char*, int, int, int);
}
static inline char* Mgr() { return F(char*, lbl_80404EDC, 0x54a0); }

// Script (name): fn_8003AEE4(manager, name, 0, 0, 1).
extern "C" void fn_80016DBC(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    fn_8003AEE4(Mgr(), name, 0, 0, 1);
    if (own && name) delete[] name;
}
