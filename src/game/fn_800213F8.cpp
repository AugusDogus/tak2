#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* gGame; int ts_PopInt(void*, int); }
extern "C" void DinkyTemple__SetLastPlayerToWin(void* a, int pa4) { F(int, F(char*, gGame, 0xdc), 0x94) = ts_PopInt(a, pa4); }
