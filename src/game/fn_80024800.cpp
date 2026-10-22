#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);

void fn_80106D1C(void*, int, float);
}

// Script (value, id): fn_80106D1C(globals + 0x3600, id, value).
extern "C" void fn_80024800(char* a, void* b) {
    float v = fn_802AB6B8(a, b);
    int id = fn_802AB650(a, b);
    fn_80106D1C(lbl_80404F64 + 0x3600, id, v);
}
