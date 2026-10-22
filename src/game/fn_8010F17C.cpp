#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8010F17C(char* p) {
    char* x = F(char*, p, 0x330);
    int r = 0;
    if (x) r = F(int, x, 0x8);
    return r;
}
