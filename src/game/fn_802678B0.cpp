#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Voice3D__ApplySpatialization(void*);
extern "C" void fn_802678B0(char* p, int v) { F(int, p, 0x70) = v; Voice3D__ApplySpatialization(p); }
