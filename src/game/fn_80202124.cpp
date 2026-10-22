#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80202124(char* p) { F(int, p, 0x264) = 0; F(int, p, 0x1b0) = 0; F(int, p, 0x1b4) = 0; }
