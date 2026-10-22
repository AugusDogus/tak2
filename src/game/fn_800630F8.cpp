#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800630F8(char* p) { F(int, p, 0x4214) = 0; }
