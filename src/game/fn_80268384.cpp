#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80382648[]; extern const float lbl_80381E8C[]; extern const float lbl_80381E90[]; int fn_8026849C(void* o); }
extern "C" char* fn_80268384(char* o, int a, int b) {
    float f0 = lbl_80381E8C[0];
    int zero = 0;
    float f13 = lbl_80381E90[0];
    F(int, o, 0x20) = zero;
    F(int, o, 0x8) = zero;
    F(int, o, 0x44) = zero;
    F(int, o, 0) = a;
    F(int, o, 4) = b;
    F(char*, o, 0x54) = lbl_80382648;
    F(float, o, 0x34) = f0;
    F(float, o, 0x38) = f13;
    F(float, o, 0x3c) = f0;
    F(float, o, 0x40) = f13;
    F(float, o, 0x2c) = f0;
    F(float, o, 0x30) = f13;
    F(int, o, 0xc) = fn_8026849C(o) ^ 1;
    F(int, o, 0x10) = fn_8026849C(o);
    F(int, o, 0x14) = 1000;
    F(int, o, 0x4c) = zero;
    F(int, o, 0x1c) = zero;
    F(int, o, 0x18) = zero;
    F(int, o, 0x48) = zero;
    F(int, o, 0x24) = zero;
    F(int, o, 0x50) = zero;
    return o;
}
