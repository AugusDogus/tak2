#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_8009BDE0(void*, float);
}

// Script (object, f): fn_8009BDE0(object, f).
extern "C" void fn_80014FA4(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float f = fn_802AB6B8(a, b);
    if (o) fn_8009BDE0(o, f);
}
