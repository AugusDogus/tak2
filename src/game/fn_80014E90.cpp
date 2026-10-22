#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);

}

// Script (object, f): set the object's +0x5d0 float.
extern "C" void fn_80014E90(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    float f = fn_802AB6B8(a, b);
    if (o) F(float, o, 0x5d0) = f;
}
