#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80345390[];
}
extern "C" void TakFirstPersonCamera__dtor(char* self, int flags) {
    F(void*, self, 0xc) = lbl_80345390;
    if (flags & 1) Heap_Delete(self);
}
