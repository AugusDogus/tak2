#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8038B1E0[]; extern const float lbl_8038A36C[]; extern const float lbl_8038A370[]; extern const float lbl_8038A374[]; extern const float lbl_8038A378[]; extern const float lbl_8038A37C[]; extern const float lbl_803D5280[]; void* fn_801BB95C(unsigned n); }
extern "C" char* fn_802F1F68(char* o) {
    F(char*, o, 8) = lbl_8038B1E0;
    int zero = 0;
    void* p = fn_801BB95C(4);
    float f12 = lbl_8038A36C[0];
    float f11 = lbl_8038A374[0];
    float f0 = lbl_8038A370[0];
    float f13 = lbl_8038A378[0];
    char* q = o + 0x60;
    F(void*, o, 0x60) = p;
    int one = 1;
    F(int, q, 0x14) = zero;
    F(int, q, 4) = zero;
    F(int, q, 8) = one;
    F(int, q, 0xc) = one;
    F(int, q, 0x10) = zero;
    F(int, o, 0x30) = one;
    F(float, o, 0x24) = f12;
    F(float, o, 0x38) = f0;
    F(int, o, 0x40) = zero;
    F(float, o, 0x48) = f13;
    F(float, o, 0x4c) = f11;
    F(int, o, 0xc) = zero;
    F(int, o, 0x10) = zero;
    F(int, o, 0x28) = zero;
    F(int, o, 0x2c) = zero;
    F(int, o, 0x34) = zero;
    F(float, o, 0x20) = f12;
    F(int, o, 0x3c) = zero;
    F(float, o, 0x44) = f11;
    float k = lbl_8038A37C[0];
    char* r = o + 0x50;
    F(float, o, 0x50) = k;
    F(float, r, 8) = k;
    F(float, r, 4) = k;
    F(float, o, 0x5c) = lbl_803D5280[0];
    return o;
}
