#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* fn_80273AA0(const char*, int, int);   // find resource
void fn_802752C4(void*, int);
void fn_80281E38(const char*, int, int);
}

// Load a data file and register its animations.
extern "C" void fn_80053C10(void*, const char* name) {
    fn_802752C4(fn_80273AA0(name, 0, 0), 1);
    fn_80281E38(name, 0, 0);
}
