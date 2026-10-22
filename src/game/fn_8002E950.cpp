#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803475F8[];
void fn_802EA668(void*, int);
}

// Particle controller init (0x14+ bytes): kind (0 when either parameter is zero), a, b; kinds 4
// and 5 also set up the attached block at +0xc.
extern "C" void fn_8002E950(char* c, int kind, float a, float b) {
    if (a == lbl_803475F8[0] || b == lbl_803475F8[0]) kind = 0;
    F(float, c, 0x8) = b;
    F(int, c, 0x0) = kind;
    F(float, c, 0x4) = a;
    if ((unsigned)(kind - 4) <= 1) fn_802EA668(c + 0xc, 0x80);
}
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=2.5,a2=4
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=0.0,a2=5
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=2.5,a2=4
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=2.5,a2=6
