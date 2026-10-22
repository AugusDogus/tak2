extern "C" {
void fn_802EE26C(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_802EE140(void* self, int flags) {
    fn_802EE26C(self);
    if (flags & 1) fn_801BB9E0(self);
}
