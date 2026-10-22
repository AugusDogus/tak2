#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_8036AE08[];
extern "C" char* fn_8017E2B8(char* p) {
    F(void*, p, 0x0) = lbl_8036AE08;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    F(int, p, 0xc) = 0;
    F(int, p, 0x10) = 0;
    F(int, p, 0x14) = 0;
    F(int, p, 0x18) = 0;
    F(int, p, 0x1c) = 0;
    return p;
}
