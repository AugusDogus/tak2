#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801FD574(char* p, float v) { F(float, p, 0x1c) = v; }
