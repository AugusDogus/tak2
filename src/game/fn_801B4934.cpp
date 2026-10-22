#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B8C0[]; extern char lbl_80379520[]; extern char lbl_803795A0[]; void fn_801B5134(void*); }
extern "C" char* fn_801B4934(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(void*, p, 0x8) = lbl_8037B8C0;
    fn_801B5134(p + 0xc);
    F(void*, p, 0xc) = lbl_80379520;
    F(void*, p, 0x8) = lbl_803795A0;
    F(int, p, 0x2c) = 0;
    return p;
}
