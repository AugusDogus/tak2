#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* fn_80273AA0(const char*, int, int);   // find resource
void fn_802752C4(void*, int);
}

// Load a data file and return it.
extern "C" void* fn_80053B90(void*, const char* name) {
    void* r = fn_80273AA0(name, 0, 0);
    fn_802752C4(r, 1);
    return r;
}
