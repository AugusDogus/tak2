#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;              // game globals
extern char* lbl_80404EDC;              // globals 2
extern char* lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_802996C4(int, float, int, float, float, int, int);
}

// Script (id, t, on, f2, f3, flag): fn_802996C4(id, t, on != 0, f2, f3, flag != 0, 0).
extern "C" void fn_8001C3C4(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int on = 1;
    float t = fn_802AB6B8(a, b);
    if (!fn_802AB650(a, b)) on = 0;
    float f2 = fn_802AB6B8(a, b);
    float f3 = fn_802AB6B8(a, b);
    int flag = fn_802AB650(a, b) ? 1 : 0;
    fn_802996C4(id, t, on, f2, f3, flag, 0);
}
