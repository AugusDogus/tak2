extern "C" {
int fn_80260120(void*, int);
void fn_8025DC50(void*);
}
extern "C" int fn_8025DBA8(void* o, int x)
{
    if (!fn_80260120(o, x)) return 0;
    fn_8025DC50(o);
    return 1;
}
