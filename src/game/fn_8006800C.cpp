extern "C" {
char* fn_80068908(void*);
char* fn_80190CB4(char*, const char*);
}
// Build "worlds\\<name>\\" into buf; the literals are game-wide merged strings (0x80351DD0, 0x80351DD8), so Equivalent.
extern "C" char* fn_8006800C(void* w, char* buf)
{
    __builtin_strcpy(buf, "worlds\\");
    fn_80190CB4(buf, fn_80068908(w));
    fn_80190CB4(buf, "\\");
    return buf;
}
