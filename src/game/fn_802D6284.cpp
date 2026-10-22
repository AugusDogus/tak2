typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(ap, last) (__builtin_next_arg(last), *(ap) = *(struct __va_list_tag*)__builtin_saveregs())
extern "C" {
extern char lbl_803DB048[];              // 8 rotating 0x200-byte buffers
extern unsigned lbl_8040593C;            // next buffer
int fn_8030C3B8(char*, const char*, va_list);   // vsprintf
}
// sprintf into the next of eight rotating static buffers; returns the buffer.
extern "C" char* fn_802D6284(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fn_8030C3B8(lbl_803DB048 + (lbl_8040593C & 7) * 0x200, fmt, ap);
    return lbl_803DB048 + (lbl_8040593C++ & 7) * 0x200;
}
