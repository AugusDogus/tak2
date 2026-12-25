extern "C" {
void fn_802EE26C(void*);
void Heap_Delete(void*);
}
extern "C" void fn_802EE140(void* self, int flags) {
    fn_802EE26C(self);
    if (flags & 1) Heap_Delete(self);
}
