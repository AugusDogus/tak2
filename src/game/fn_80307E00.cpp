#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8038B220[];
}
extern "C" void fn_80307E00(char* self, int flags) {
    F(void*, self, 0x8) = lbl_8038B220;
    if (flags & 1) Heap_Delete(self);
}
