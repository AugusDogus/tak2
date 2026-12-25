#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036DA80[]; void SfxLoop_Stop(void*); void Heap_Delete(void*); }
extern "C" void fn_80141144(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036DA80;
    if (F(int, self, 0x13c)) SfxLoop_Stop(self + 0x13c);
    if (flags & 1) Heap_Delete(self);
}
