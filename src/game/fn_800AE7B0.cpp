#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800B03A8(void*);
extern "C" void fn_800AE7B0(char* p) { char* s = p + 0x410; if (F(int, s, 0xb8) < 0) fn_800B03A8(s); }
