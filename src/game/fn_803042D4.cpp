extern "C" {
void Heap_Delete(void*);
}
extern "C" void fn_803042D4(void* self, int flags) { if (flags & 1) Heap_Delete(self); }
