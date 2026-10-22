#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8011A85C(char* p, int v) { F(int, p, 0x21c) = v; }
