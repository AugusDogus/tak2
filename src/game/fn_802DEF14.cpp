extern "C" {
char* strcpy(char* d);
char* strcat(char* d, const char* s);
}
extern "C" char* fn_802DEF14(int a, int b, const char* name, char* out)
{
    strcpy(out);
    strcat(out, name);
    return out;
}
