#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80142A54(char* p) { return F(int, p, 0x78) != 0; }
