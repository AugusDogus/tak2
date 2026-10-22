#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;              // game globals
extern char* lbl_80404EDC;              // globals 2
extern char* lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_8006CBE0(void*, int);
void fn_80071814(void*);
}

// Script: fn_8006CBE0(globals, 0); fn_80071814(music manager).
extern "C" void fn_8001C0B8(void) {
    fn_8006CBE0(lbl_80404F64, 0);
    fn_80071814(F(void*, lbl_80404EDC, 0x54a4));
}
