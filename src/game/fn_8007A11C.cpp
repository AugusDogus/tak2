#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8007A11C(char* p) {
    char* x = F(char*, p, 0x374);
    if (!x) return 0;
    return F(int, x, 0x98);
}
