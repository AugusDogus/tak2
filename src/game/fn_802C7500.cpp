#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802C7500(char* p) {
    if (F(unsigned char, p, 0x10) & 1) return 1;
    return 0;
}
