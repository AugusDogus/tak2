// GCC 2.95 PowerPC va_list (va-ppc.h): va_start copies the __builtin_saveregs block.
typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(AP, LAST) (__builtin_next_arg(LAST), *(AP) = *(struct __va_list_tag*)__builtin_saveregs())
extern "C" {
void fn_8030C3B8(char*, const char*, va_list);   // vsprintf
int fn_80190E70(const char*);            // strlen
int fn_801BFA14(void*, const char*, int);
}
// Stream printf.
extern "C" void fn_801BFB08(void* s, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    char buf[0x400];
    fn_8030C3B8(buf, fmt, ap);
    fn_801BFA14(s, buf, fn_80190E70(buf));
}
