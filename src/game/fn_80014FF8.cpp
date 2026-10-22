#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_8009A874(void*, int);
}

// Script (object, on, f): fn_8009A874(object, on); when off, also set its +0x534 float.
extern "C" void fn_80014FF8(char* a, void* b) {
    int on = 1;
    char* o = fn_801D5FBC(a, b, 1);
    if (!fn_802AB650(a, b)) on = 0;
    float f = fn_802AB6B8(a, b);
    if (o) {
        fn_8009A874(o, on);
        if (!on) F(float, o, 0x534) = f;
    }
}
