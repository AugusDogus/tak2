extern "C" {
void* fn_802646F8(float x, int, int);
void fn_802686CC(void* p, float x);
int fn_80264668(int pa3, int pa4, float x) {
    void* p = fn_802646F8(x, pa3, pa4);
    if (p == 0) return 0;
    fn_802686CC(p, x);
    return 1;
}
}
