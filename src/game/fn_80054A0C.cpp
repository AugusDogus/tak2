#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80373510[];
}
extern "C" void fn_80054A0C(char* self, int flags) {
    F(void*, self, 0x500c) = lbl_80373510;
    if (flags & 1) Heap_Delete(self);
}
