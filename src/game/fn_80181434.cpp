#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_80344EA0[];
extern "C" void fn_80181434(char* p, int b) { F(int, p, 0x0) = b; F(void*, p, 0x10) = lbl_80344EA0; }
