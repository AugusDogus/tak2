// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
struct List { GP(void) data; S32 count; S32 cap; S32 grow; S32 clear; S32 flag; };
void* Heap_New(int);
void* Heap_NewArray(int);
extern S32 lbl_803828B0[];

char* SoundDriver__ConstructBase(char* self) {
    int cap = 0x28;
    int grow = 8;
    int z = 0;

    PORT_F(GP(S32), self, 0x60) = lbl_803828B0;
    List* list = (List*)Heap_New(0x18);
    list->data = Heap_NewArray(0xA0);
    list->cap = cap;
    list->grow = grow;
    list->flag = 1;
    PORT_F(S32, self, 8) = 1;
    char* p = self + 0x1C;
    PORT_F(S32, self, 0xC) = z;
    list->count = z;
    list->clear = z;
    PORT_F(GP(List), self, 0) = list;
    PORT_F(S32, self, 4) = z;
    int n = 4;
    do {
        PORT_F(S32, p, 0) = 0;
        p -= 4;
        n -= 1;
    } while (n);
    return self;
}
}
