#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801B5C70(char* p) {
    int r = 0;
    if (F(int, p, 0x8)) r = F(int, p, 0x4);
    return r;
}
