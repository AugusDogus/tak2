#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8011E6A8(char* p, int v) { F(int, p, 0x3d4) = v; }
