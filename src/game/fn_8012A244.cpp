#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8012A244(char* p) {
    if (F(int, p, 0x53c)) return F(int, p, 0x538);
    return 0;
}
