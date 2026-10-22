#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B8C0[]; extern char lbl_80366348[]; extern char lbl_803663C8[]; void fn_8017E0F4(void*); }
extern "C" char* fn_800E9DAC(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(void*, p, 0x8) = lbl_8037B8C0;
    fn_8017E0F4(p + 0xc);
    F(void*, p, 0xc) = lbl_80366348;
    F(void*, p, 0x8) = lbl_803663C8;
    F(int, p, 0x2c) = 0;
    return p;
}
