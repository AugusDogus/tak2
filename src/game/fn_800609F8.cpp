#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80350CEC[]; }
extern "C" void fn_800609F8(char* p) { F(float, p, 0x60) = lbl_80350CEC[0]; }
