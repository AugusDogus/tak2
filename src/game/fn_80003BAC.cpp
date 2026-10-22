#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80003BAC(char* p) {
    char* o = F(char*, p, 0x0);
    int s = F(int, o, 0x32c);
    if (s == 9) return 0;
    if (F(int, o, 0x210) > 2) {
        if (s) F(int, p, 0x8) = s;
        return 1;
    }
    return 0;
}
