#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802C6C78(char* p) { return F(signed char, p, 0x13); }
