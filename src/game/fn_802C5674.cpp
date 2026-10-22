extern "C" {
void fn_802C56B4(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_802C5674(void* self, int flags) {
    fn_802C56B4(self);
    if (flags & 1) fn_801BB9E0(self);
}
