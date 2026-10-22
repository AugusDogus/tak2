typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(AP, LAST) (__builtin_next_arg(LAST), *(AP) = *(struct __va_list_tag*)__builtin_saveregs())
extern "C" void fn_802C57B0(void* o, const char* f, va_list ap);
extern "C" void fn_802C571C(void* o, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fn_802C57B0(o, fmt, ap);
}
