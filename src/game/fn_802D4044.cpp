#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802D4044(char* p) {
    char* x = F(char*, p, 0x168);
    int r = 0;
    if (x) r = F(int, x, 0x0);
    return r;
}
