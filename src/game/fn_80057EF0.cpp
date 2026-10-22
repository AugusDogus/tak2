#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" const float lbl_803500E4[];

extern "C" char* fn_80057EF0(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x14) = 0;
    F(float, p, 0x4) = lbl_803500E4[0];
    F(float, p, 0x8) = lbl_803500E4[0];
    F(float, p, 0xc) = lbl_803500E4[0];
    F(float, p, 0x10) = lbl_803500E4[0];
    return p;
}
