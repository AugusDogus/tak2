#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* ts_PopActor(void*, void*, int);
extern "C" void Simple__SetSaveGameSaveAndRespawn(void* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(unsigned, o, 0x108) = (F(unsigned, o, 0x108) & 0xffffff) | 0x30000000;
}
