extern "C" {
void Heap_Delete(void*);
}
extern "C" void fn_8030670C(void* self, int flags) { if (flags & 1) Heap_Delete(self); }
