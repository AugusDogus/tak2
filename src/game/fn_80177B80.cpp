extern "C" {
void fn_80177BD4(void*);
void Heap_Delete(void*);
}
extern "C" void fn_80177B80(void* self, int flags) {
    fn_80177BD4(self);
    if (flags & 1) Heap_Delete(self);
}
