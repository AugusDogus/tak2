#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8038A894[], lbl_8038A898[], lbl_8038A89C[], lbl_8038A8A0[], lbl_8038A8A4[], lbl_8038A8A8[], lbl_8038A8AC[];
extern const float lbl_8038A8B0[], lbl_8038A8B4[], lbl_8038A8B8[], lbl_8038A8BC[], lbl_8038A8C0[], lbl_8038A8C4[];
void* memset(void*, int, unsigned);
}
extern "C" void fn_802FDC60(char* o)
{
    memset(o, 0, 0x860);
    float a = lbl_8038A894[0], b = lbl_8038A898[0], c = lbl_8038A89C[0], d = lbl_8038A8A0[0];
    float e = lbl_8038A8A4[0], f = lbl_8038A8A8[0], g = lbl_8038A8AC[0];
    F(unsigned char, o, 0xc) = 0x7f;
    F(unsigned char, o, 0xd) = 4;
    F(float, o, 0x14) = b;
    F(float, o, 0x18) = c;
    F(int, o, 0x2c) = 1;
    F(float, o, 0x80c) = e;
    F(float, o, 0x810) = f;
    F(float, o, 0x818) = g;
    F(unsigned char, o, 0x40d) = 1;
    F(int, o, 0x808) = 0;
    F(int, o, 0) = 0;
    F(unsigned char, o, 0x40c) = 1;
    F(float, o, 4) = a;
    F(float, o, 8) = a;
    F(unsigned char, o, 0xe) = 0;
    F(unsigned char, o, 0xf) = 0;
    F(unsigned char, o, 0x10) = 0;
    F(unsigned char, o, 0x11) = 0;
    F(float, o, 0x1c) = a;
    F(float, o, 0x20) = d;
    F(float, o, 0x30) = d;
    F(float, o, 0x34) = d;
    F(float, o, 0x854) = d;
    F(int, o, 0x24) = 0;
    F(float, o, 0x814) = g;
    F(int, o, 0x28) = 0;
    F(float, o, 0x81c) = a;
    float h = lbl_8038A8B8[0], i0 = lbl_8038A8B0[0], j0 = lbl_8038A8B4[0], k0 = lbl_8038A8BC[0], l0 = lbl_8038A8C0[0], m0 = lbl_8038A8C4[0];
    F(float, o, 0x824) = j0;
    F(float, o, 0x828) = d;
    F(float, o, 0x834) = a;
    F(float, o, 0x838) = i0;
    F(float, o, 0x83c) = k0;
    F(float, o, 0x844) = h;
    F(float, o, 0x84c) = l0;
    F(float, o, 0x848) = m0;
    F(float, o, 0x820) = i0;
    F(float, o, 0x82c) = h;
    F(float, o, 0x830) = a;
    F(float, o, 0x840) = h;
    for (int i = 0; i <= 9; i++) {
        int idx = i * 100;
        for (int j = 0; j < 10; j++) {
            F(unsigned char, o, 0x420 + idx) = 1;
            F(unsigned char, o, 0x421 + idx) = 0;
            F(unsigned char, o, 0x422 + idx) = 1;
            F(unsigned char, o, 0x423 + idx) = 1;
            F(unsigned char, o, 0x424 + idx) = 0;
            F(unsigned char, o, 0x425 + idx) = 0;
            F(unsigned char, o, 0x426 + idx) = 0;
            F(unsigned char, o, 0x427 + idx) = 0;
            F(unsigned char, o, 0x428 + idx) = 0;
            F(unsigned char, o, 0x429 + idx) = 0;
            idx += 10;
        }
    }
    for (int k = 0; k < 5; k++) {
        int s = k * 0xb0;
        F(int, o, 0x9c + s) = k;
        F(float, o, 0x104 + s) = a;
        F(float, o, 0x108 + s) = a;
        F(float, o, 0x10c + s) = d;
        F(float, o, 0x110 + s) = d;
        F(float, o, 0x128 + s) = a;
        F(float, o, 0x12c + s) = a;
        F(float, o, 0x130 + s) = a;
        F(float, o, 0x134 + s) = d;
        F(float, o, 0x138 + s) = a;
        F(float, o, 0x13c + s) = d;
        F(float, o, 0x120 + s) = d;
        F(float, o, 0x124 + s) = a;
        F(int, o, 0x114 + s) = 0;
        F(int, o, 0x118 + s) = 0;
        F(int, o, 0x11c + s) = 0;
    }
}
