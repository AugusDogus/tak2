#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);

void fn_802A4D0C(int, int);
}

// Script (object): stop the object's glow effect and clear +0x6744.
extern "C" void fn_800244C0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if (F(int, o, 0x6748)) fn_802A4D0C(F(int, o, 0x6748), 1);
    if (F(int, o, 0x6744)) F(int, o, 0x6744) = 0;
}
