extern "C" {
void* fn_80264414(float x, int, int);
void fn_80267958(void* p, float x);
int fn_8026422C(float x, int pa3, int pa4) {
    void* p = fn_80264414(x, pa3, pa4);
    if (p == 0) return 0;
    fn_80267958(p, x);
    return 1;
}
}
