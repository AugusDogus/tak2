#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_8034532C[];
extern "C" void fn_800055D4(char* p, float f) { if (f != lbl_8034532C[0]) F(float, p, 0x3c) = f; }
