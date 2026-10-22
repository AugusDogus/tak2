#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803803BC[];
extern int lbl_80405768;
extern unsigned lbl_80405BCC;
extern char lbl_803D6AD4[];
void* fn_801BA0CC(int, int);
void* memset(void*, int, unsigned);
void fn_8023AFB8(void*);
int fn_802A52FC(char*);
void* __builtin_new(unsigned);
int fn_801C0F80(void);
int fn_8023D93C(void*, void*, int);
}
extern "C" void fn_8023A9C0(char* o) {
    int z = 0;
    void* m = fn_801BA0CC(0x1cc, 8);
    F(void*, o, 0x80) = m;
    memset(m, 0, 0x1cc);
    char* b = F(char*, o, 0x80);
    F(char*, b, 0x94) = b + 0xb0;
    char* b2 = F(char*, o, 0x80);
    F(char*, b2, 0x100) = b2;
    fn_8023AFB8(o);
    F(int, o, 0x84) = z;
    F(float, o, 0x7c) = lbl_803803BC[0];
    F(int, o, 0x88) = z;
    F(int, o, 0x8c) = z;
    F(int, o, 0x90) = z;
    F(int, o, 0x10c) = z;
    F(int, o, 0xac) = z;
    F(unsigned, o, 0x10) |= lbl_80405BCC;
    int* c = &lbl_80405768;
    int v = *c;
    F(int, o, 0x110) = v;
    *c = v + 1;
    F(int, o, 0xa0) = z;
    F(int, o, 0xa4) = z;
    F(int, o, 0x98) = z;
    F(int, o, 0x9c) = z;
    F(int, o, 0x94) = 1;
    F(int, o, 0x108) = fn_802A52FC(lbl_803D6AD4);
    F(int, o, 0x118) = z;
    void* x = __builtin_new(0x10);
    F(int, o, 0xa8) = fn_8023D93C(x, o, fn_801C0F80());
}
