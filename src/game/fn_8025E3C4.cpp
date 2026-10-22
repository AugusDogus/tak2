#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8025E3C4(char* p) { return F(int, F(char*, p, 0x4), 0xc); }
