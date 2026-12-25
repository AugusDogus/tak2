#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void UiAnimator__Reset(void*);
void Heap_Delete(void*);
extern char lbl_80389918[];
}
extern "C" void fn_802C68FC(char* self, int flags) {
    F(void*, self, 0x2c) = lbl_80389918;
    UiAnimator__Reset(self);
    if (flags & 1) Heap_Delete(self);
}
