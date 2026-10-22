#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_8009C0C4(void*, float);
}

// Script (object, time): fn_8009C0C4(object, time).
extern "C" void fn_80015084(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    float f = fn_802AB6B8(a, b);
    if (o) fn_8009C0C4(o, f);
}
