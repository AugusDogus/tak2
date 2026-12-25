#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int MemFree(void*);
extern "C" void Heap_Delete(void*);
extern "C" void fn_802EA61C(char* self, int flags) {
    if (F(void*, self, 0x0)) MemFree(F(void*, self, 0x0));
    if (flags & 1) Heap_Delete(self);
}
