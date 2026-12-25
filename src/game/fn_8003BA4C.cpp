#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int EffectHandle__Release(void*);

// Release the two cutscene handles.
extern "C" void fn_8003BA4C(char* p) {
    if (F(void*, p, 0x50)) EffectHandle__Release(F(void*, p, 0x50));
    if (F(void*, p, 0x54)) EffectHandle__Release(F(void*, p, 0x54));
    F(void*, p, 0x50) = 0;
    F(void*, p, 0x54) = 0;
}
