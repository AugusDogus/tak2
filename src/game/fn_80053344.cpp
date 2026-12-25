#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801C0320(void);
int fn_8003AC08(void*, int);
void File__DestroyAll(int);
}

extern "C" int fn_80053344(char* h) {
    fn_801C0320();
    fn_8003AC08(F(void*, h, 0x54a0), 1);
    File__DestroyAll(1);
    return 1;
}
