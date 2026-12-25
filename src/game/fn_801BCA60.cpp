extern "C" { extern void* gProfilerRecords; extern void* lbl_80405660; int MemFree(void*); }
extern "C" void fn_801BCA60() {
    if (gProfilerRecords) { MemFree(gProfilerRecords); gProfilerRecords = 0; }
    if (lbl_80405660) { MemFree(lbl_80405660); lbl_80405660 = 0; }
}
