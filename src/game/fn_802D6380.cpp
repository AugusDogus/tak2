extern "C" {
void memcpy(void*, const void*, ...);
int fn_802D6350(const char*);            // strlen (null-safe)
}
// strcpy for possibly null strings; returns the new length.
extern "C" int fn_802D6380(char* d, const char* s)
{
    if (d) {
        *d = 0;
        if (s) memcpy(d, s, fn_802D6350(s) + 1);
    }
    return fn_802D6350(d);
}
