#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8038A174[];
extern const float lbl_8038A178[];
extern float lbl_80405FAC[1];
void* fn_801BA0CC(int, int);
void fn_801BD5C4(void*, void*, void*, int);
void fn_8029AEA0(void*, int, int);
}
extern "C" char* fn_802E84CC(char* o, char* src, float a, float b, float c, float d, float e, int r5, int r6, int r7, int r8, int r9)
{
    if (!src)
        src = F(char*, o, 4);
    if (!src)
        return 0;
    char* n = (char*)fn_801BA0CC(0x178, 8);
    if (!n)
        return 0;
    fn_801BD5C4(src, n, n + 0xb0, 1);
    float Z = lbl_8038A174[0];
    float O = lbl_8038A178[0];
    F(char*, n, 0xf0) = src;
    F(float, n, 0xf8) = e;
    F(int, n, 0xf4) = 0;
    F(int, n, 0x108) = r5;
    F(int, n, 0x10c) = r6;
    F(int, n, 0x138) = 0;
    F(int, n, 0x148) = 0;
    F(float, n, 0x13c) = Z;
    F(float, n, 0x144) = Z;
    F(float, n, 0x140) = O;
    F(int, n, 0x128) = r7;
    F(int, n, 0x110) = 0;
    F(float, n, 0x14c) = c * c;
    F(float, n, 0x120) = O;
    F(float, n, 0x12c) = O;
    F(float, n, 0x130) = Z;
    F(float, n, 0x134) = O;
    F(float, n, 0x124) = O;
    if (b > a) {
        F(float, n, 0x150) = a;
        F(float, n, 0x154) = O / (b - a);
    } else {
        F(float, n, 0x154) = Z;
        F(float, n, 0x150) = Z;
    }
    F(unsigned short, n, 2) |= 0x1480;
    F(unsigned char, n, 1) |= 0x82;
    F(float, n, 0x160) = d;
    F(int, n, 0x164) = r8;
    F(int, n, 0x168) = r9;
    F(float, n, 0x158) = Z;
    F(float, n, 0x15c) = Z;
    F(float, n, 0x10) = O;
    F(float, n, 0x4c) = O;
    F(float, n, 0x48) = Z;
    F(float, n, 0x14) = Z;
    F(float, n, 0x18) = Z;
    F(float, n, 0x1c) = Z;
    F(float, n, 0x20) = Z;
    F(float, n, 0x24) = O;
    F(float, n, 0x28) = Z;
    F(float, n, 0x2c) = Z;
    F(float, n, 0x30) = Z;
    F(float, n, 0x34) = Z;
    F(float, n, 0x38) = O;
    F(float, n, 0x3c) = Z;
    F(float, n, 0x40) = Z;
    F(float, n, 0x44) = lbl_80405FAC[0];
    char* head = F(char*, o, 0x10);
    if (!head) {
        F(char*, o, 0x14) = n;
        F(char*, o, 0x10) = n;
        F(char*, n, 0x170) = head;
        F(char*, n, 0x174) = head;
    } else {
        F(int, n, 0x174) = 0;
        F(char*, n, 0x170) = F(char*, o, 0x14);
        F(char*, F(char*, o, 0x14), 0x174) = n;
        F(char*, o, 0x14) = n;
    }
    F(int, o, 0x1c)++;
    fn_8029AEA0(n, 0, 0);
    return n;
}
