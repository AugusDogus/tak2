#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B8C0[]; extern char lbl_8036AD50[]; extern char lbl_8036ADD0[]; void fn_8017E2B8(void*); }
extern "C" char* fn_80149CE4(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(void*, p, 0x8) = lbl_8037B8C0;
    fn_8017E2B8(p + 0xc);
    F(void*, p, 0xc) = lbl_8036AD50;
    F(void*, p, 0x8) = lbl_8036ADD0;
    F(int, p, 0x2c) = 0;
    return p;
}
