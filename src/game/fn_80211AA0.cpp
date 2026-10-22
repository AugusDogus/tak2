#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80211AA0(char* p, float a, float b) { F(float, p, 0x1c) = a; F(float, p, 0x20) = b; }
