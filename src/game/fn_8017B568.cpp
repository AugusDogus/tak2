#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80366130[]; }
extern "C" void fn_8017B568(char* p) { F(float, p, 0x1b8) = lbl_80366130[0]; }
