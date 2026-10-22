#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void* fn_80287730(int);
void fn_80293748(void*, float, int);
}

// Script (id, f): fn_80293748(fn_80287730(id), f, 0) for a nonzero id.
extern "C" void fn_80015154(char* a, void* b) {
    int id = fn_802AB650(a, b);
    float f = fn_802AB6B8(a, b);
    if (id) fn_80293748(fn_80287730(id), f, 0);
}
