#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80366348[]; extern char lbl_803663C8[]; void fn_800E9FE4(void*); void fn_8017E128(void*, int); void fn_801CEC4C(void*, int); }
extern "C" void fn_800E9E14(char* p, int flags) {
    F(void*, p, 0xc) = lbl_80366348;
    F(void*, p, 0x8) = lbl_803663C8;
    fn_800E9FE4(p);
    fn_8017E128(p + 0xc, 0);
    fn_801CEC4C(p, flags);
}
