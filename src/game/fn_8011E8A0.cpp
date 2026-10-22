#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8011E8A0(char* p) { F(float, p, 0x1a8) = F(float, p, 0x134); }
