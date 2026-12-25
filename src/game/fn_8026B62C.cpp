#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_803826B8[];
}
extern "C" void fn_8026B62C(char* self, int flags) {
    F(void*, self, 0x28) = lbl_803826B8;
    if (flags & 1) Heap_Delete(self);
}
