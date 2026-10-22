#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80152F48(char* p) { return F(int, p, 0xc) != 0; }
