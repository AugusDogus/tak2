extern "C" {
int ts_PopActor(void*, int, int);
void fn_800E144C(void);
}
extern "C" void RRWoody__RespawnOnSpline(void* a, int b) { ts_PopActor(a, b, 0); fn_800E144C(); }
