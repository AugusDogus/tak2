#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void fn_8009C0C4(void*, float);
}

// Script (object, time): fn_8009C0C4(object, time).
extern "C" void Pickup__SetDeathTimer(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    float f = ts_PopFloat(a, b);
    if (o) fn_8009C0C4(o, f);
}
