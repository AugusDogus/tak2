extern "C" {
void fn_802F3C6C(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_802F39E4(void* self, int flags) {
    fn_802F3C6C(self);
    if (flags & 1) fn_801BB9E0(self);
}
