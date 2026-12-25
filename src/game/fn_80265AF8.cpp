#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void EnvSoundSource__StopVoice(void*);
void Heap_Delete(void*);
extern char lbl_803823D0[];
}
extern "C" void fn_80265AF8(char* self, int flags) {
    F(void*, self, 0x28) = lbl_803823D0;
    EnvSoundSource__StopVoice(self);
    if (flags & 1) Heap_Delete(self);
}
