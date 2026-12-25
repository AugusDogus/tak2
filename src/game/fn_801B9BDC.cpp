// ppcdiff-run: PPC_CR1EQ=1 PPC_ARGS=a1=3
// ppcdiff-run: PPC_ARGS=a1=10
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct VaList { unsigned char gpr; unsigned char fpr; unsigned char reserved[2]; GP(char) overflow_arg_area; GP(char) reg_save_area; } VaList;
extern char lbl_80379EEC[11];
extern char lbl_80379EF8[];
extern int fn_8030C3B8(char *buf, const char *fmt, VaList ap);
extern void *__builtin_saveregs(void);
extern int fn_801B9D98(void *);
extern int fn_801BD388(void *);
extern unsigned fn_801BD404(void *);
extern void fn_801B77D8(const char *, ...);
void fn_801B9BDC(int indent, void *block, int arg2, const char *fmt, ...) {
    char buf[1000];
    char indentStr[11];
    __builtin_memcpy(indentStr, lbl_80379EEC, 11);
    __builtin_next_arg(fmt);
    fn_8030C3B8(buf, fmt, *(VaList *)__builtin_saveregs());
    indentStr[indent] = 0;
    fn_801B77D8(lbl_80379EF8, indentStr, arg2, buf, fn_801B9D98(block), fn_801BD388(block), fn_801BD404(block));
}
}
