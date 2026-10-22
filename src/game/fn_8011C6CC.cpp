#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80360170[]; }
extern "C" void fn_8011C6CC(char* p) { F(float, p, 0x120) = lbl_80360170[0]; }
