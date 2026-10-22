#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80382290[]; extern const float lbl_80381E04[]; void fn_80264054(void* o, int, int, int); void fn_80264CB8(void* o); void fn_80266F74(void* o, void* p); }
extern "C" char* fn_80266150(char* o, int pa4, int pa5, int pa6) {
    int n = 4;
    char* p = o + 0x184;
    fn_80264054(o, pa4, pa5, pa6);
    F(char*, o, 0x3c) = lbl_80382290;
    fn_80264CB8(o + 0xd0);
    int zero = 0;
    char* r = o + 0x1f4;
    F(int, r, 4) = zero;
    float f = lbl_80381E04[0];
    int one = 1;
    F(int, o, 0x1f4) = zero;
    F(int, r, 8) = one;
    F(int, r, 0xc) = zero;
    F(float, o, 0xcc) = f;
    F(int, o, 0x180) = zero;
    F(int, o, 0xb0) = zero;
    F(int, o, 0xb8) = zero;
    F(int, o, 0xbc) = zero;
    F(int, o, 0xb4) = zero;
    F(int, o, 0xc0) = zero;
    F(int, o, 0xc8) = zero;
    F(float, o, 0xc4) = f;
    F(int, o, 0x17c) = zero;
    do { fn_80266F74(o, p); p += 0x1c; } while (--n);
    F(int, o, 0x208) = n;
    F(int, o, 0xac) = 1;
    F(int, o, 0x204) = n;
    return o;
}
