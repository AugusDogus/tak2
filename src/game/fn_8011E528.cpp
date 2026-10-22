#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8011E528(char* p) { F(int, p, 0x3c0) = 1; }
