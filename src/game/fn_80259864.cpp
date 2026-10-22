#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80259864(char* p) {
    int r = 0;
    if (F(int, p, 0x16c)) r = F(int, p, 0x160);
    return r;
}
