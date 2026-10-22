#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80360574[]; }
extern "C" void fn_8011E8AC(char* p) { F(float, p, 0x1a8) = lbl_80360574[0]; }
