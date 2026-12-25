#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* ts_PopActor(void*, void*, int); int ts_PopInt(void*, void*); }
extern "C" void Simple__SetActiveLOD(void* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(int, o, 0x3f0) = ts_PopInt(a, b);
}
