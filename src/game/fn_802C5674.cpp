extern "C" {
void DebugSession__Close(void*);
void Heap_Delete(void*);
}
extern "C" void fn_802C5674(void* self, int flags) {
    DebugSession__Close(self);
    if (flags & 1) Heap_Delete(self);
}
