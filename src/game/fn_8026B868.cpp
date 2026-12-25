#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80382318[];
}
extern "C" void fn_8026B868(char* self, int flags) {
    F(void*, self, 0x8) = lbl_80382318;
    if (flags & 1) Heap_Delete(self);
}
