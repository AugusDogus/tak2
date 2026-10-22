extern "C" {
void fn_801CED5C(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_801CECC4(void* self, int flags) {
    fn_801CED5C(self);
    if (flags & 1) fn_801BB9E0(self);
}
