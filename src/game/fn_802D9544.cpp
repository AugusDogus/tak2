#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_803854EC[];
extern "C" void fn_802D9544(char* p, float f) { F(float, p, 0x1bc) = f + lbl_803854EC[0]; }
