#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern float lbl_803467AC[];
int fn_8011B9B8(void*, int, int, float);
}

// Script (object, v): fn_8011B9B8(object +0x5bf8, v, 0, 1.0).
extern "C" void Avatar__AddItemToInventory(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    fn_8011B9B8(F(void*, o, 0x5bf8), v, 0, lbl_803467AC[0]);
}
