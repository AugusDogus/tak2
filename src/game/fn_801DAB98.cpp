#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Simple__ForceFirstFrame(char* p) { F(int, F(char*, p, 0xc8), 0x248) = 1; }
