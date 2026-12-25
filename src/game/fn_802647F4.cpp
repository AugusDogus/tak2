#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int SfxPlayer__StopAllVoices(void*);
void Heap_Delete(void*);
extern char lbl_803825E0[];
}
extern "C" void fn_802647F4(char* self, int flags) {
    F(void*, self, 0x3c) = lbl_803825E0;
    SfxPlayer__StopAllVoices(self);
    if (flags & 1) Heap_Delete(self);
}
