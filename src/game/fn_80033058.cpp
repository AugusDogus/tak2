#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Heap_Delete(void*);
extern "C" void fn_80033058(char* self, int flags) {
    if (F(void*, self, 0x0)) Heap_Delete(F(void*, self, 0x0));
    if (flags & 1) Heap_Delete(self);
}
