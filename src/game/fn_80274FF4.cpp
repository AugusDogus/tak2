extern "C" {
void* fn_8027342C(int);
void* fn_8027345C(void);
void* Database__FindObjectByType(void*, int, int, int, int, int, int, int);
}
extern "C" void* Database__FindObjectInLoadedFiles(int a, int b, int c)
{
    for (void* p = fn_8027342C(12); p; p = fn_8027345C()) {
        void* r = Database__FindObjectByType(p, a, b, 0, 0, 0, c, 0);
        if (r) return r;
    }
    return 0;
}
