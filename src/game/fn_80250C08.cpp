#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80250C08(char* p) {
    char* x = F(char*, p, 0x184);
    if (!x) return 0;
    return F(int, x, 0x1c);
}
