#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void SoundBank__Release(void*);
void Heap_Delete(void*);
extern char lbl_80382A40[];
}
extern "C" void fn_8025E378(char* self, int flags) {
    F(void*, self, 0xc) = lbl_80382A40;
    SoundBank__Release(self);
    if (flags & 1) Heap_Delete(self);
}
