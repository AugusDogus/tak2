#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_8009B6CC(void*);
}

// Script (object): fn_8009B6CC(object).
extern "C" void fn_80014F44(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    if (o) fn_8009B6CC(o);
}
