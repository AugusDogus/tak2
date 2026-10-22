#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_80344D60[];
extern "C" void fn_800034A0(char* p, int b) { F(int, p, 0x0) = b; F(void*, p, 0x4) = lbl_80344D60; }
