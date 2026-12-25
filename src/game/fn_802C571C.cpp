typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(AP, LAST) (__builtin_next_arg(LAST), *(AP) = *(struct __va_list_tag*)__builtin_saveregs())
extern "C" void DebugSession__VPrintf(void* o, const char* f, va_list ap);
extern "C" void DebugSession__Printf(void* o, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    DebugSession__VPrintf(o, fmt, ap);
}
