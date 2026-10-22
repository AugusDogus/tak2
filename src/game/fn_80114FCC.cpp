#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80114FCC(char* p) { return F(int, F(char*, p, 0x2d0), 0x0); }
