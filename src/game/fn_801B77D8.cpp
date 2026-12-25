// ppcdiff-run: PPC_CR1EQ=1
// ppcdiff-run: PPC_CR1EQ=1 PPC_FEWVALS=2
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

extern char lbl_803D4674[];
extern int fn_8030C3B8(char *buf, const char *fmt, __va_list ap);
extern char *__builtin_saveregs(void);

void fn_801B77D8(const char *fmt, ...) {
    __va_list ap;

    __builtin_next_arg(fmt);
    __builtin_memcpy(ap, __builtin_saveregs(), sizeof(__va_list));
    fn_8030C3B8(lbl_803D4674, fmt, ap);
}
}
