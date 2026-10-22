#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
extern float lbl_80346920[], lbl_80346924[], lbl_80346928[];
char* fn_802AB73C(void*, void*, S32*);
int fn_80190E70(const char*);           // strlen
void fn_80260538(void*);
void fn_802602B8(void*, float);
void fn_8025DC20(void*, const char*, int, float, float);
}

// Script (name): for a non-empty name, restart lbl_80405788 and play name on it. The name is not
// freed, as in the original.
extern "C" void fn_8001C5A8(char* a, void* b) {
    int own = 0;
    char* name = fn_802AB73C(a, b, &own);
    if (fn_80190E70(name)) {
        fn_80260538(lbl_80405788);
        fn_802602B8(lbl_80405788, lbl_80346920[0]);
        fn_8025DC20(lbl_80405788, name, 1, lbl_80346924[0], lbl_80346928[0]);
    }
}
