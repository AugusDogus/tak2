#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);

void fn_80106BA0(void*, int, int, float, float);
}

// Script (id, v0, v1, mode): fn_80106BA0(globals + 0x3600, id, mode, v0, v1).
extern "C" void fn_8002485C(char* a, void* b) {
    int id = fn_802AB650(a, b);
    float v0 = fn_802AB6B8(a, b);
    float v1 = fn_802AB6B8(a, b);
    int m = fn_802AB650(a, b);
    fn_80106BA0(lbl_80404F64 + 0x3600, id, m, v0, v1);
}
