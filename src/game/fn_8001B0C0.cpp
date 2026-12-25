extern "C" {
int ts_PopActor(void*, int, int);
int fn_80118F64(void);
}
extern "C" void Avatar__ResetDoorTimer(void* a, int b) { ts_PopActor(a, b, 0); fn_80118F64(); }
