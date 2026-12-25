// platform_crash.cpp - optional crash backtrace for debugging (TAK2_CRASHBT=1). POSIX only (macOS, Linux, Android >= 33, iOS); a no-op elsewhere.
// NOTE for other platforms: on Windows this would use SetUnhandledExceptionFilter + CaptureStackBackTrace.
#include <cstdio>
#include <cstdlib>
#if defined(__APPLE__) || defined(__linux__)
#include <csignal>
#include <execinfo.h>
#include <unistd.h>
void (*g_crash_extra)(FILE*) = nullptr;   // set by main: e.g. the last native overrides entered (all-on discovery)
extern unsigned char* g_guest_mem1;
static void on_crash(int sig, siginfo_t* si, void*) {
    fprintf(stderr, "\n*** signal %d at address %p\n", sig, si ? si->si_addr : nullptr);
    if (si && g_guest_mem1) {   // inside the guest reservation: native code dereferenced a guest address (a bad guest pointer, like the interpreter's "bad read")
        long long off = (long long)((const char*)si->si_addr - (const char*)g_guest_mem1);
        if (off >= -0x80000000LL && off < 0x80000000LL) fprintf(stderr, "*** guest address %08X\n", (unsigned)(0x80000000u + (unsigned)off));
    }
    if (g_crash_extra) g_crash_extra(stderr);
    if (getenv("TAK2_CRASHBT")) { void* bt[40]; int n = backtrace(bt, 40); backtrace_symbols_fd(bt, n, 2); }
    _exit(128 + sig);
}
void install_crash_backtrace() {
    if (!getenv("TAK2_CRASHBT") && !getenv("AURORA_HIDDEN")) return;   // hidden (offscreen) runs always exit quietly on a crash: no macOS crash-report dialog
    struct sigaction sa = {}; sa.sa_sigaction = on_crash; sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, nullptr); sigaction(SIGBUS, &sa, nullptr); sigaction(SIGABRT, &sa, nullptr); sigaction(SIGTRAP, &sa, nullptr); sigaction(SIGILL, &sa, nullptr);
}
#elif defined(_WIN32)
#include <windows.h>
static LONG WINAPI on_crash(EXCEPTION_POINTERS* ep) {
    fprintf(stderr, "\n*** exception %08lX at address %p\n", ep->ExceptionRecord->ExceptionCode, ep->ExceptionRecord->ExceptionAddress);
    void* bt[40]; USHORT n = CaptureStackBackTrace(0, 40, bt, nullptr); for (USHORT i = 0; i < n; i++) fprintf(stderr, "  %p\n", bt[i]);   // addresses only; resolve with the PDB
    return EXCEPTION_EXECUTE_HANDLER;
}
void install_crash_backtrace() { if (getenv("TAK2_CRASHBT")) SetUnhandledExceptionFilter(on_crash); }
#else
void install_crash_backtrace() {}
#endif
