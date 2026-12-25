// GCC 2.95 PowerPC va_list (va-ppc.h): va_start copies the __builtin_saveregs block.
typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(AP, LAST) (__builtin_next_arg(LAST), *(AP) = *(struct __va_list_tag*)__builtin_saveregs())
extern "C" void fn_801C3458(void*, int, const char*, va_list);
// Log message at level 2.
extern "C" void CmdCon__PrintNotify(void* log, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fn_801C3458(log, 2, fmt, ap);
}
