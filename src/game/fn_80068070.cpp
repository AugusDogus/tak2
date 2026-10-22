extern "C" {
char* fn_80068908(void*);
char* fn_80190CB4(char*, const char*);
}
// Build "worlds\\<name>\\<file>" into buf; the literals are game-wide merged strings (0x80351DD0, 0x80351DD8), so Equivalent.
extern "C" char* fn_80068070(void* w, char* buf, const char* file)
{
    __builtin_strcpy(buf, "worlds\\");
    fn_80190CB4(buf, fn_80068908(w));
    fn_80190CB4(buf, "\\");
    fn_80190CB4(buf, file);
    return buf;
}
