#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036E398[]; void SfxLoop_Stop(void*); void Heap_Delete(void*); }
extern "C" void fn_80152EB8(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036E398;
    if (F(int, self, 0x54)) SfxLoop_Stop(self + 0x54);
    if (flags & 1) Heap_Delete(self);
}
