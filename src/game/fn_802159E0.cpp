#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802159E0(char* p) { return F(int, p, 0x0) != 0; }
