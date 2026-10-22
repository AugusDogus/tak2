#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800B6374(void*);
extern "C" void fn_800B64AC(char* p, int v) { F(int, p, 0x858) = v; fn_800B6374(p); }
