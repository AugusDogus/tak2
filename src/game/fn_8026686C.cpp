#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8026686C(char* p) { F(int, p, 0x208) = 0; }
