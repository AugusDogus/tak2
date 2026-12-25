#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036E278[]; void SfxLoop_Stop(void*); void Heap_Delete(void*); }
extern "C" void fn_80145A58(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036E278;
    if (F(int, self, 0x170)) SfxLoop_Stop(self + 0x170);
    if (flags & 1) Heap_Delete(self);
}
