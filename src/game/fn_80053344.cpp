#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801C0320(void);
void fn_8003AC08(void*, int);
void fn_801BFE2C(int);
}

extern "C" int fn_80053344(char* h) {
    fn_801C0320();
    fn_8003AC08(F(void*, h, 0x54a0), 1);
    fn_801BFE2C(1);
    return 1;
}
