extern "C" {
char* CWorld_GetLevelDir(void*);
char* strcat(char*, const char*);
}
// Build "worlds\\<name>\\<file>" into buf; the literals are game-wide merged strings (0x80351DD0, 0x80351DD8), so Equivalent.
extern "C" char* fn_80068070(void* w, char* buf, const char* file)
{
    __builtin_strcpy(buf, "worlds\\");
    strcat(buf, CWorld_GetLevelDir(w));
    strcat(buf, "\\");
    strcat(buf, file);
    return buf;
}
