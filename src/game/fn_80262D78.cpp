#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80382728[];
}
extern "C" void fn_80262D78(char* self, int flags) {
    F(void*, self, 0x50) = lbl_80382728;
    if (flags & 1) Heap_Delete(self);
}
