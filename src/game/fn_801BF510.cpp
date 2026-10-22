extern "C" {
void fn_801BF868(void*);
void fn_801BB9E0(void*);
}
extern "C" void fn_801BF510(void* self, int flags) {
    fn_801BF868(self);
    if (flags & 1) fn_801BB9E0(self);
}
