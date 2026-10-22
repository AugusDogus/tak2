#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800B0534(void*, float);
extern "C" void fn_800AE7E0(char* p, float pf1) { char* s = p + 0x410; if (F(int, s, 0xb8) < 0) fn_800B0534(s, pf1); }
