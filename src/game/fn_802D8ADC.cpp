#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80385444[];
extern "C" void fn_802D8ADC(char* p, float f) { F(float, p, 0x1b0) = f + lbl_80385444[0]; }
