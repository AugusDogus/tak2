extern "C" {
void memcpy(void*, const void*, ...);
int EzString__StrLen(const char*);            // strlen (null-safe)
}
// strcpy for possibly null strings; returns the new length.
extern "C" int EzString__StrCopy(char* d, const char* s)
{
    if (d) {
        *d = 0;
        if (s) memcpy(d, s, EzString__StrLen(s) + 1);
    }
    return EzString__StrLen(d);
}
