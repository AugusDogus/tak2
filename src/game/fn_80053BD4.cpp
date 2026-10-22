#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_801BFD8C(const char*, void*, int);

// Load a font from memory and mark it resident.
extern "C" void fn_80053BD4(void*, const char* name, void* data, int size) {
    char* f = fn_801BFD8C(name, data, size);
    if (f) F(int, f, 0x8) = 1;
}
