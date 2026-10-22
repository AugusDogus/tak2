#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* lbl_80404F64; void fn_80146D00(void*, int); }
extern "C" void fn_800058C4() {
    char* g = lbl_80404F64;
    char* x = 0;
    if (F(int, g, 0x3e4)) x = F(char*, g, 0x3dc);
    fn_80146D00(F(char*, x, 0x414) + 0x8, 0x14);
}
