extern "C" {
void TableReader__Close(void*);
void Heap_Delete(void*);
}
extern "C" void fn_801CECC4(void* self, int flags) {
    TableReader__Close(self);
    if (flags & 1) Heap_Delete(self);
}
