typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow_arg_area;
    char* reg_save_area;
} va_list[1];
extern "C" {
void fn_8030C3B8(char*, const char*, va_list);   // vsprintf
void fn_801C3428(void*, int, const char*);
}
// Format and log a message.
extern "C" void fn_801C3458(void* log, int level, const char* fmt, va_list ap)
{
    char buf[0x400];
    fn_8030C3B8(buf, fmt, ap);
    fn_801C3428(log, level, buf);
}
