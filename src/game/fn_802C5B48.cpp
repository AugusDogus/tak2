#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Heap_DeleteArray(void*);
extern "C" void Heap_Delete(void*);
extern "C" void DebugWindow__Destroy(char* self, int flags) {
    if (F(void*, self, 0x88)) Heap_DeleteArray(F(void*, self, 0x88));
    if (flags & 1) Heap_Delete(self);
}
