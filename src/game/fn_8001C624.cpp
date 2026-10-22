#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;              // game globals
extern char* lbl_80404EDC;              // globals 2
extern char* lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_80067674(void*, int, float);
}

// Script (t): fn_80067674(globals, 1, t).
extern "C" void fn_8001C624(char* a, void* b) {
    float t = fn_802AB6B8(a, b);
    fn_80067674(lbl_80404F64, 1, t);
}
