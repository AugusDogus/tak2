#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800B0C60(void*);
extern "C" void fn_800AE810(char* p) { char* s = p + 0x410; if (F(int, s, 0xb8) < 0) fn_800B0C60(s); }
