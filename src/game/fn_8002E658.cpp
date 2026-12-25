#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

int fn_8011A730(void*);
}

// Script (object, mode): 1 if the object's counter (+0x6524) exceeds 6 (mode 0) or 3 (mode 1),
// fn_8011A730 accepts it and its model has flag 0x40000.
extern "C" void IsJujuAttackAvailable(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int r;
    switch (ts_PopInt(a, b)) {
    case 0:
        if (F(int, o, 0x6524) <= 6) goto no;
        break;
    case 1:
        if (F(int, o, 0x6524) <= 3) goto no;
        break;
    default:
        goto no;
    }
    if (fn_8011A730(F(void*, o, 0x5bf8)) == 0) goto no;
    r = 1;
    if (!(F(unsigned, F(char*, o, 0x80), 0x104) & 0x40000)) {
    no:
        r = 0;
    }
    ts_PushInt(a, b, r);
}
