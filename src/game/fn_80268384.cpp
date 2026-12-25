// Three pairs of (value, step) at +0x2c, +0x34 and +0x3c start at (1, 0).
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80382648[]; int fn_8026849C(void* o); }
extern "C" char* fn_80268384(char* o, int a, int b) {
    F(int, o, 0x20) = 0;
    F(int, o, 0x8) = 0;
    F(int, o, 0x44) = 0;
    F(int, o, 0) = a;
    F(int, o, 4) = b;
    F(char*, o, 0x54) = lbl_80382648;
    F(float, o, 0x2c) = 1.0f;
    F(float, o, 0x30) = 0.0f;
    F(float, o, 0x34) = 1.0f;
    F(float, o, 0x38) = 0.0f;
    F(float, o, 0x3c) = 1.0f;
    F(float, o, 0x40) = 0.0f;
    F(int, o, 0xc) = fn_8026849C(o) ^ 1;
    F(int, o, 0x10) = fn_8026849C(o);
    F(int, o, 0x14) = 1000;
    F(int, o, 0x1c) = 0;
    F(int, o, 0x18) = 0;
    F(int, o, 0x48) = 0;
    F(int, o, 0x24) = 0;
    F(int, o, 0x50) = 0;
    F(int, o, 0x4c) = 0;
    return o;
}
