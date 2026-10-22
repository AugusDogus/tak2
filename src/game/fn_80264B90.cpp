#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80264B90(char* p) { return F(int, p, 0x28) == 0x1; }
