#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8038B0F8[];
}
extern "C" void fn_80308B38(char* self, int flags) {
    F(void*, self, 0x28) = lbl_8038B0F8;
    if (flags & 1) Heap_Delete(self);
}
