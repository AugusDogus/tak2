#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802685A8(char* p) { return F(int, p, 0x20) == 0x3; }
