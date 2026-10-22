#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo lbl_80399440[];

}

// Script: push flag +0xc4.
extern "C" void fn_80021450(char* a, void* b) {
    fn_802AB564(a, b, F(int, lbl_80404EDC, 0xc4));
}
