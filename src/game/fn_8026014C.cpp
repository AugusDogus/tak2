#include "port/types.h"
extern "C" {
void fn_80190DEC(char* d, const char* s);
int fn_80190E70(const char* s);
void fn_80190CB4(char* d, const char* s);
extern char lbl_803819F0[];
struct A { S32 a; S32 valid; char path[1]; };
void fn_8026014C(A* self, const char* s) {
    if (s == 0) { self->valid = 0; return; }
    self->valid = 1;
    fn_80190DEC(self->path, s);
    if (self->path[fn_80190E70(self->path) - 1] != '\\')
        fn_80190CB4(self->path, lbl_803819F0);
}
}
