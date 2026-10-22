#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8012A260(char* p) {
    if (F(int, p, 0x540)) return F(int, p, 0x538);
    return 0;
}
