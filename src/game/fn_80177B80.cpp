extern "C" {
void fn_80177BD4(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_80177B80(void* self, int flags) {
    fn_80177BD4(self);
    if (flags & 1) fn_801BB9E0(self);
}
