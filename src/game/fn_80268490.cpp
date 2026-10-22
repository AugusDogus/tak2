#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80268490(char* p) { return F(int, F(char*, p, 0x4), 0x0); }
