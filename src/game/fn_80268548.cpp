#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80268548(char* p) {
    if (F(int, p, 0x10)) return F(int, p, 0x18);
    return -1;
}
