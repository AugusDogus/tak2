#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8010F250(char* p) {
    char* x = F(char*, p, 0x330);
    if (!x) return 0;
    return F(int, x, 0x4);
}
