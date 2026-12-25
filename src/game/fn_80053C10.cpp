#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* dblLoad(const char*, int, int);   // find resource
void Database__SetPersistent(void*, int);
int AnimationTable__Load(const char*, int, int);
}

// Load a data file and register its animations.
extern "C" void fn_80053C10(void*, const char* name) {
    Database__SetPersistent(dblLoad(name, 0, 0), 1);
    AnimationTable__Load(name, 0, 0);
}
