#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80382318[]; extern char lbl_803822C8[]; extern char lbl_803822F0[]; extern const float lbl_80381D24[]; extern const float lbl_80381D28[]; void fn_8026553C(void* p); }
extern "C" char* fn_80264CB8(char* o) {
    char* a = o + 0x10;
    char* b = o + 0x24;
    char* vt = lbl_80382318;
    F(char*, a, 8) = vt;
    float z = lbl_80381D24[0];
    F(float, o, 0x10) = z;
    float k = lbl_80381D28[0];
    F(char*, a, 8) = lbl_803822C8;
    F(float, a, 4) = k;
    F(float, a, 0x10) = z;
    F(char*, b, 8) = vt;
    F(float, o, 0x24) = z;
    F(char*, b, 8) = lbl_803822F0;
    F(float, b, 4) = k;
    F(float, b, 0x10) = z;
    int zero = 0;
    F(int, o, 0) = zero;
    F(int, o, 8) = zero;
    F(int, o, 4) = zero;
    fn_8026553C(o + 0x38);
    fn_8026553C(o + 0x70);
    F(int, o, 0xc) = zero;
    F(int, o, 0xa8) = zero;
    return o;
}
