extern "C" {
void DisplayShake__Reset(void*);
void Heap_Delete(void*);
}
extern "C" void fn_802F39E4(void* self, int flags) {
    DisplayShake__Reset(self);
    if (flags & 1) Heap_Delete(self);
}
