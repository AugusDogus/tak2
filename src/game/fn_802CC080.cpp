#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC080(char* p, int x, int y) { F(int, p, 0x46c) = y; F(int, p, 0x470) = x; }
