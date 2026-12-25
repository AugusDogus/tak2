#include "port/types.h"
extern "C" {
int strcpy(char* d, const char* s);
int strlen(const char* s);
int strcat(char* d, const char* s);
extern char lbl_803819F0[];
struct A { S32 a; S32 valid; char path[1]; };
void fn_8026014C(A* self, const char* s) {
    if (s == 0) { self->valid = 0; return; }
    self->valid = 1;
    strcpy(self->path, s);
    if (self->path[strlen(self->path) - 1] != '\\')
        strcat(self->path, lbl_803819F0);
}
}
