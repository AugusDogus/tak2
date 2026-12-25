extern "C" {
char* fn_80190DEC(char* d);
char* fn_80190CB4(char* d, const char* s);
}
extern "C" char* fn_802DEF14(int a, int b, const char* name, char* out)
{
    fn_80190DEC(out);
    fn_80190CB4(out, name);
    return out;
}
