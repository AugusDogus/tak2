#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void fn_8009BDE0(void*, float);
}

// Script (object, f): fn_8009BDE0(object, f).
extern "C" void Pickup__Disable(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float f = ts_PopFloat(a, b);
    if (o) fn_8009BDE0(o, f);
}
