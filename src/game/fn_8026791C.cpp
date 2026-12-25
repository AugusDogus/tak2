#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Voice3D__ApplySpatialization(void*);
extern "C" void fn_8026791C(char* p, int v) { F(int, p, 0x74) = v; Voice3D__ApplySpatialization(p); }
