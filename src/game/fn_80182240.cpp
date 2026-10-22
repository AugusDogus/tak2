extern "C" { void fn_802D6D6C(void*, int); void fn_802D2124(void*, int); void fn_8005F980(void*, int); }
extern "C" void fn_80182240(char* p, int flags) {
    fn_802D6D6C(p + 0x168c, 2);
    fn_802D2124(p + 0x14f0, 2);
    fn_8005F980(p, flags);
}
