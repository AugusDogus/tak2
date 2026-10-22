#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802684C0(char* p) { return F(int, p, 0x8) != 0; }
