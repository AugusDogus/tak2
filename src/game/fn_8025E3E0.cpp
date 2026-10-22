#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8025E3E0(char* p) { return F(int, F(char*, p, 0x8), 0x8); }
