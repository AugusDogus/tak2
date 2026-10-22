#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_802AB650(void*, void*);
extern "C" void fn_80005BA8(void* a, void* b) {
    char* o = fn_802AB650(a, b);
    F(char*, o, 0x1e8) = fn_802AB650(a, b);
}
