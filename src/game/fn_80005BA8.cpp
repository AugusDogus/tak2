#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* ts_PopInt(void*, void*);
extern "C" void Avatar__SetUseEvent(void* a, void* b) {
    char* o = ts_PopInt(a, b);
    F(char*, o, 0x1e8) = ts_PopInt(a, b);
}
