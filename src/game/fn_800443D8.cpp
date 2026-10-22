#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_800443D8(char* p) { return F(int, p, 0x46658); }
