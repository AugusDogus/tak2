#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void CSimple_UpdateCollisionMask(void*);
extern "C" void fn_801E3D78(char* p, int v) { F(int, p, 0x4b4) = v; CSimple_UpdateCollisionMask(p); }
