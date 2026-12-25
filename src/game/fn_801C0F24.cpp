extern "C" {
void* fn_8026A61C(void*);
void* fn_80268480(void*);
}
// Program of a parameter handle (0 if none).
extern "C" void* Sound__GetHandleVoice(void* h)
{
    if (!h) return 0;
    void* a = fn_8026A61C(h);
    if (!a) return 0;
    return fn_80268480(a);
}
