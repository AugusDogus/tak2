#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8036E050[];
}
extern "C" void fn_8011A6FC(char* self, int flags) {
    F(void*, self, 0x220) = lbl_8036E050;
    if (flags & 1) Heap_Delete(self);
}
