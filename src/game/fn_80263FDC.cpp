extern "C" {
void* fn_80264024(float x, int, int);
void Voice2D__SetPan(void* p, float x);
int fn_80263FDC(float x, int pa3, int pa4) {
    void* p = fn_80264024(x, pa3, pa4);
    if (p == 0) return 0;
    Voice2D__SetPan(p, x);
    return 1;
}
}
