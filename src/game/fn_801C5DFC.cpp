// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
struct VL { GP(void) data; S32 count; S32 cap; S32 grow; S32 clear; S32 flag; };
struct VC {
    char name[32];
    S32 owner;
    S32 m24;
    GP(VL) vars;
    S32 m2C;
    GP(VL) subs;
};

char* strncpy(char*, const char*, unsigned int);
void* Heap_New(int);
void* Heap_NewArray(int);

VC* VariableContext__Construct(VC* self, char* name, int owner) {
    char* p28 = (char*)self + 0x28;
    VL* list = (VL*)Heap_New(0x18);
    int clear = 0;
    list->data = Heap_NewArray(32);
    self->vars = list;
    list->cap = 8;
    list->grow = 8;
    list->clear = 0;
    list->flag = 0;
    list->count = 0;
    PORT_F(S32, p28, 4) = 1;
    strncpy(self->name, name, 0x1F);
    self->name[0x1F] = 0;
    self->owner = owner;
    self->m24 = 0;
    if (owner != 0) {
        int grow = 0x80;
        VL* l2 = (VL*)Heap_New(0x18);
        void* arr = Heap_NewArray(32);
        l2->flag = 1;
        l2->data = arr;
        l2->cap = 8;
        l2->grow = grow;
        l2->count = 0;
        l2->clear = 0;
        self->subs = l2;
    } else {
        VL* l3 = (VL*)Heap_New(0x18);
        l3->flag = owner;
        l3->grow = 0x80;
        self->subs = l3;
        l3->count = owner;
        l3->cap = owner;
        l3->clear = owner;
        l3->data = (void*)owner;
    }
    return self;
}
}
