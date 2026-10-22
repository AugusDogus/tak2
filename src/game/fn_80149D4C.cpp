#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036AD50[]; extern char lbl_8036ADD0[]; void fn_8014A6CC(void*); void fn_8017E2EC(void*, int); void fn_801CEC4C(void*, int); }
extern "C" void fn_80149D4C(char* p, int flags) {
    F(void*, p, 0xc) = lbl_8036AD50;
    F(void*, p, 0x8) = lbl_8036ADD0;
    fn_8014A6CC(p);
    fn_8017E2EC(p + 0xc, 0);
    fn_801CEC4C(p, flags);
}
