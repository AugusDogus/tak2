#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803664B8[]; extern char lbl_80366538[]; void fn_800E998C(void*); void fn_8017DF64(void*, int); void fn_801CEC4C(void*, int); }
extern "C" void fn_800E9484(char* p, int flags) {
    F(void*, p, 0xc) = lbl_803664B8;
    F(void*, p, 0x8) = lbl_80366538;
    fn_800E998C(p);
    fn_8017DF64(p + 0xc, 0);
    fn_801CEC4C(p, flags);
}
