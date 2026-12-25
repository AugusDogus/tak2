extern "C" {
int ts_PopInt(void*, void*);
void fn_801E18E4(int, int);
void ts_PushInt(void*, void*, int);
}

// Script (obj): fn_801E18E4(obj, 3) for a nonzero obj; returns 0 (the cleared handle).
extern "C" void DeleteControlSurface(char* a, void* b) {
    int o = ts_PopInt(a, b);
    if (o) {
        fn_801E18E4(o, 3);
        o = 0;
    }
    ts_PushInt(a, b, o);
}
