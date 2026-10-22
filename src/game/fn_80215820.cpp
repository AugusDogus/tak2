#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80215820(char* p) { return F(int, p, 0x0) != 0; }
