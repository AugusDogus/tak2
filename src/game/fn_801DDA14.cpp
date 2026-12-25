#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* ts_PopActor(void* a, void* b, int c); void ts_PushInt(void* a, void* b, int c); }
extern "C" void Mover__CheckOnGround(void* a, void* b) { char* o = ts_PopActor(a, b, 0); ts_PushInt(a, b, F(int, o, 0x500)); }
