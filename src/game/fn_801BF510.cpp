extern "C" {
int File__Release(void*);
void Heap_Delete(void*);
}
extern "C" void File_Close(void* self, int flags) {
    File__Release(self);
    if (flags & 1) Heap_Delete(self);
}
