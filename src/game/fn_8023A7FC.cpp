#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80381640[]; extern char lbl_80381570[]; extern int lbl_80405BBC; extern int lbl_80405BEC; void fn_8023A9C0(void* o); }
extern "C" char* fn_8023A7FC(char* o, char* s) {
    F(char*, o, 0x30) = lbl_80381640;
    int zero = 0;
    char* vt2 = lbl_80381570;
    int one = 1;
    F(int, o, 0) = F(int, s, 0);
    F(int, o, 4) = F(int, s, 4);
    F(int, o, 8) = F(int, s, 8);
    int c = F(int, s, 0xc);
    F(int, o, 0x10) = zero;
    F(int, o, 0x14) = zero;
    F(int, o, 0x18) = zero;
    F(int, o, 0x1c) = zero;
    F(int, o, 0x20) = zero;
    F(int, o, 0xc) = c;
    F(int, o, 0x10) = lbl_80405BBC;
    F(int, o, 0x14) = lbl_80405BEC;
    F(int, o, 0x18) = lbl_80405BBC;
    F(int, o, 0x1c) = lbl_80405BBC;
    int t = lbl_80405BBC;
    F(int, o, 0x24) = one;
    F(int, o, 0x20) = t;
    F(int, o, 0x28) = zero;
    F(int, o, 0x2c) = zero;
    F(char*, o, 0x30) = vt2;
    fn_8023A9C0(o);
    return o;
}
