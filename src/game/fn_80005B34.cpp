#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* lbl_80404F64; void fn_802AB564(void*, void*, int); }
extern "C" void fn_80005B34(void* a, void* b) {
    int r = 0;
    int s = F(int, F(char*, lbl_80404F64, 0x3a0), 0x4);
    if (s == 8 || s == 0x15 || s == 0x27) r = 1;
    fn_802AB564(a, b, r);
}
