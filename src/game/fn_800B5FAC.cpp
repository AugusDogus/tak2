#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800939F8(void*, int);
extern "C" void fn_800B5FAC(char* p) { F(int, p, 0x970) = 0; fn_800939F8(p, 0); }
