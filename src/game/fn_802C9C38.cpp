#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C9C38(char* p) { F(int, p, 0x84) = F(int, p, 0x88); }
