extern "C" {
char* CWorld_GetLevelDir(void*);
char* strcat(char*, const char*);
}
// Build "worlds\\<name>\\" into buf; the literals are game-wide merged strings (0x80351DD0, 0x80351DD8), so Equivalent.
extern "C" char* fn_80067FA8(void* w, char* buf)
{
    __builtin_strcpy(buf, "worlds\\");
    strcat(buf, CWorld_GetLevelDir(w));
    strcat(buf, "\\");
    return buf;
}
