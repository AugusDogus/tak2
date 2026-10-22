#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80379520[]; extern char lbl_803795A0[]; void fn_801B4D40(void*); void fn_801B5168(void*, int); void fn_801CEC4C(void*, int); }
extern "C" void fn_801B499C(char* p, int flags) {
    F(void*, p, 0xc) = lbl_80379520;
    F(void*, p, 0x8) = lbl_803795A0;
    fn_801B4D40(p);
    fn_801B5168(p + 0xc, 0);
    fn_801CEC4C(p, flags);
}
