// ppcdiff-run: PPC_CR1EQ=1 PPC_ARGS=a1=3
// ppcdiff-run: PPC_ARGS=a1=10
struct VaTag { unsigned char gpr; unsigned char fpr; unsigned short pad; char* overflow; char* regsave; };
extern "C" {
int fn_8030C3B8(char*, const char*, VaTag); int fn_801B77D8(const char*, ...);   // in a2=3
char* fn_801B9D98(void*); int fn_801BD388(void*); int fn_801BD404(void*);
}
// Log "<indent><tag><message> [0x<id> (a:b)]" in green, message formatted from the varargs.
extern "C" void fn_801B9BDC(int indent, void* o, const char* tag, const char* fmt, ...) {
    char buf[0x3e8];
    char pad[11] = "          ";
    VaTag* ap = (VaTag*)__builtin_saveregs();
    fn_8030C3B8(buf, fmt, *ap);
    pad[indent] = 0;
    char* id = fn_801B9D98(o);
    int a = fn_801BD388(o);
    int b = fn_801BD404(o);
    fn_801B77D8("%s%s%s [0x%s (%d:%d)]\x1b[0m\n", pad, tag, buf, id, a, b);
}
