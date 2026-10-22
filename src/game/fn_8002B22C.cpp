#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

int fn_8013D230(void*);
void fn_8012EC78(void*, int);
}
struct Obj { char pad[0x40c]; GP(char) parts[12]; };

// Script: in weapon mode 11, when the weapon is idle, fn_8012EC78(weapon +0x638, 0).
extern "C" void fn_8002B22C(char* a) {
    char* self = F(char*, a, 0xc8);
    if (F(int, self, 0x32c) == 0xb) {
        GP(char)* parts = ((Obj*)self)->parts;
        if (fn_8013D230(parts[0xb]) == 0) fn_8012EC78(F(void*, parts[F(int, self, 0x32c)], 0x638), 0);
    }
}
