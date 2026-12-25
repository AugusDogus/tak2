extern "C" {
void fn_8005812C(void*);
void Heap_Delete(void*);
}
extern "C" void fn_80057F1C(void* self, int flags) {
    fn_8005812C(self);
    if (flags & 1) Heap_Delete(self);
}
