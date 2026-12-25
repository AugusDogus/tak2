#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void LevelObjectList__FreeEntry(void*, void*);
extern "C" void fn_802F6978(char* p) {
    void* x;
    while ((x = F(void*, p, 0x40)) != 0) LevelObjectList__FreeEntry(p, x);
}
