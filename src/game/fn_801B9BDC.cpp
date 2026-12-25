// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct VaList { unsigned char gpr; unsigned char fpr; unsigned char reserved[2]; GP(char) overflow_arg_area; GP(char) reg_save_area; } VaList;
extern char lbl_80379EEC[11];
extern char lbl_80379EF8[];
extern int vsprintf(char *buf, const char *fmt, VaList ap);
extern void *__builtin_saveregs(void);
extern int fn_801B9D98(void *);
extern int MemBlock__GetSizePlusPadding(void *);
extern unsigned fn_801BD404(void *);
extern void DebugPrintf(const char *, ...);
void MemHeap__PrintBlock(int indent, void *block, int arg2, const char *fmt, ...) {
    char buf[1000];
    char indentStr[11];
    __builtin_memcpy(indentStr, lbl_80379EEC, 11);
    __builtin_next_arg(fmt);
    vsprintf(buf, fmt, *(VaList *)__builtin_saveregs());
    indentStr[indent] = 0;
    DebugPrintf(lbl_80379EF8, indentStr, arg2, buf, fn_801B9D98(block), MemBlock__GetSizePlusPadding(block), fn_801BD404(block));
}
}
