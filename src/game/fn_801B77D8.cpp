// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    unsigned char reserved[2];
    GP(char) overflow_arg_area;
    GP(char) reg_save_area;
} __va_list[1];

extern char gDebugStream[];
extern int vsprintf(char *buf, const char *fmt, __va_list ap);
extern char *__builtin_saveregs(void);

void DebugPrintf(const char *fmt, ...) {
    __va_list ap;

    __builtin_next_arg(fmt);
    __builtin_memcpy(ap, __builtin_saveregs(), sizeof(__va_list));
    vsprintf(gDebugStream, fmt, ap);
}
}
