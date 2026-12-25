#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80382AA8[];
}
extern "C" void fn_8026B6B4(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80382AA8;
    if (flags & 1) Heap_Delete(self);
}
