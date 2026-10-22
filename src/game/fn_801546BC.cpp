#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801546BC(char* p) {
    char* x = F(char*, F(char*, p, 0x8), 0xc);
    if (!x) return 0;
    return F(int, x, 0x98);
}
