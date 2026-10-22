#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037AD88[]; void fn_801C4B18(void*, int, int, int, int, int, int); }
extern "C" char* fn_801C4DF8(char* p, int b, int c, int d, int e, int f, int g, int h) {
    fn_801C4B18(p, b, c, e, f, g, h);
    F(int, p, 0x48) = d;
    F(void*, p, 0x4) = lbl_8037AD88;
    return p;
}
