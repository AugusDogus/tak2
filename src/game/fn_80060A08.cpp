#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80350CF0[]; }
extern "C" void fn_80060A08(char* p) { F(float, p, 0x60) = lbl_80350CF0[0]; }
