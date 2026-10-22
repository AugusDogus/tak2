#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_8035F320[]; }
extern "C" void fn_80104A14(char* p) { F(float, p, 0x38) = lbl_8035F320[0]; }
