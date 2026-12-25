#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80345088[];
}
extern "C" void fn_80004404(char* self, int flags) {
    F(void*, self, 0x4) = lbl_80345088;
    if (flags & 1) Heap_Delete(self);
}
