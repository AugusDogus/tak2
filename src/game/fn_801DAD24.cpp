#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, void*); char* ts_PopActor(void*, void*, int); }
extern "C" void Simple__SetAlwaysOnStage(void* a, void* b) {
    int v = ts_PopInt(a, b) != 0;
    F(int, ts_PopActor(a, b, 0), 0x258) = v;
}
