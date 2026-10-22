#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_800B73F8(char* p) { return F(int, p, 0x928) == 5; }
