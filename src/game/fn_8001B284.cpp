extern "C" {
int ts_PopActor(void*, int, int);
void fn_800AA4F0(void);
}
extern "C" void TriggerBox__Reset2(void* a, int b) { ts_PopActor(a, b, 0); fn_800AA4F0(); }
