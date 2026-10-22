#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8025F378(char* p) { return F(int, F(char*, p, 0x0), 0x4); }
