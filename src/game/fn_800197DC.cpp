#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8011BC54(void*, int, int, float);
}

struct Comp {
    char pad[0x18];
    struct { F32 w; S32 x, y; } e[34];
    S32 cur, unk1b4, next;
    // v is one of the two current states, or has a positive weight
    bool Active(int v) { return cur == v || next == v || e[v].w > 0.0f; }
};

// Script (object, v): fn_8011BC54(component, v, 0, 1.0) when v is one of the component's two
// current states or its weight for v is positive.
extern "C" void Avatar__RemoveItemFromInventory(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    if (F(Comp*, o, 0x5bf8)->Active(v)) fn_8011BC54(F(void*, o, 0x5bf8), v, 0, 1.0f);
}
