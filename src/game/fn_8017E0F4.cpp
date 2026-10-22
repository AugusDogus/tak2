#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_80366438[];
extern "C" char* fn_8017E0F4(char* p) {
    F(void*, p, 0x0) = lbl_80366438;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    F(int, p, 0xc) = 0;
    F(int, p, 0x10) = 0;
    F(int, p, 0x14) = 0;
    F(int, p, 0x18) = 0;
    F(int, p, 0x1c) = 0;
    return p;
}
