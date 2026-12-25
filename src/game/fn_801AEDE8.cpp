#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80379218[];
}
extern "C" void fn_801AEDE8(char* self, int flags) {
    F(void*, self, 0xe8) = lbl_80379218;
    if (flags & 1) Heap_Delete(self);
}
