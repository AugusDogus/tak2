extern "C" {
void fn_8005812C(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_80057F1C(void* self, int flags) {
    fn_8005812C(self);
    if (flags & 1) fn_801BB9E0(self);
}
