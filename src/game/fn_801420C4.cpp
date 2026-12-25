#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void MoveSheepToTarget(char* p) { F(int, p, 0x134) |= 0x1; }
