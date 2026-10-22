#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80145D74(char* p) {
    char* x = F(char*, F(char*, p, 0xc), 0x7c);
    if (!x) return 0;
    return F(int, x, 0x98);
}
