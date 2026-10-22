// ppcdiff-run: PPC_CR1EQ=1
// ppcdiff-run: PPC_CR1EQ=1 PPC_FEWVALS=2
struct VaTag { unsigned char gpr; unsigned char fpr; unsigned short pad; char* overflow; char* regsave; };
extern "C" { extern char lbl_803D4674[]; int fn_8030C3B8(char*, const char*, VaTag); }
// printf-style wrapper: formats fmt/... into lbl_803D4674. (va_list is the EABI struct returned
// by __builtin_saveregs; no stdarg.h in the ProDG tree.)
extern "C" void fn_801B77D8(const char* fmt, ...) {
    VaTag* ap = (VaTag*)__builtin_saveregs();
    fn_8030C3B8(lbl_803D4674, fmt, *ap);
}
