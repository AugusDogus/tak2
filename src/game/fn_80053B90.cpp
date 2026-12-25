#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* dblLoad(const char*, int, int);   // find resource
void Database__SetPersistent(void*, int);
}

// Load a data file and return it.
extern "C" void* fn_80053B90(void*, const char* name) {
    void* r = dblLoad(name, 0, 0);
    Database__SetPersistent(r, 1);
    return r;
}
