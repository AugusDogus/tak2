#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B8C0[]; extern char lbl_803664B8[]; extern char lbl_80366538[]; void fn_8017DF30(void*); }
extern "C" char* fn_800E941C(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(void*, p, 0x8) = lbl_8037B8C0;
    fn_8017DF30(p + 0xc);
    F(void*, p, 0xc) = lbl_803664B8;
    F(void*, p, 0x8) = lbl_80366538;
    F(int, p, 0x2c) = 0;
    return p;
}
