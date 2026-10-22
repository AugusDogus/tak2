extern "C" { void fn_802D2124(void*, int); void fn_802D6D6C(void*, int); void fn_802CC374(void*, int); }
extern "C" void fn_802DC388(char* p, int flags) {
    fn_802D2124(p + 0x204, 2);
    fn_802D6D6C(p + 0x18, 2);
    fn_802CC374(p, flags);
}
