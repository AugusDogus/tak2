// Skip spaces and tabs.
extern "C" const char* String__SkipWhitespace(const char* p)
{
    while ((signed char)*p == ' ' || (signed char)*p == '\t') p++;
    return p;
}
