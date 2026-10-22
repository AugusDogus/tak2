#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_8037F018[]; }
extern "C" void fn_802154A0(char* p) { F(float, p, 0xcc) = lbl_8037F018[0]; }
