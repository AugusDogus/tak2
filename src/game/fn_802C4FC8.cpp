#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802C4FC8(char* p) { return F(int, F(char*, p, 0x20), 0x4); }
