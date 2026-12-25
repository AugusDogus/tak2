#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void SoundGroup__ReleaseVoice(void*, void*);
extern "C" void fn_8026956C(char* p) {
    void* x;
    while ((x = F(void*, p, 0x48)) != 0) SoundGroup__ReleaseVoice(p, x);
}
