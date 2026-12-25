#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void* ParticleEmitter_Create(void*, void*, char*, int, int, int, int, int, int);
extern "C" void fn_800EA584(char* p, void* x) {
    if (x) x = ParticleEmitter_Create(x, p + 0xd8, F(char*, p, 0x48) + 0x64, 0, 0, 0, 0, 0, -1);
    F(void*, p, 0x238) = x;
}
