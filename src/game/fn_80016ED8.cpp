#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;              // globals (+0x54a0 = music/sound manager)
extern GP(char) lbl_8040572C;
char* fn_802AB73C(void*, void*, S32*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);

}
static inline char* Mgr() { return F(char*, lbl_80404EDC, 0x54a0); }

// Script: manager flag bit 11 (+0x4c & 0x800).
extern "C" void fn_80016ED8(char* a, void* b) {
    fn_802AB564(a, b, (F(unsigned, Mgr(), 0x4c) >> 11) & 1);
}
