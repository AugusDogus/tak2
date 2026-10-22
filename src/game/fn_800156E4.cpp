extern "C" {
int fn_802AB650(void*, void*);
void fn_801E18E4(int, int);
void fn_802AB564(void*, void*, int);
}

// Script (obj): fn_801E18E4(obj, 3) for a nonzero obj; returns 0 (the cleared handle).
extern "C" void fn_800156E4(char* a, void* b) {
    int o = fn_802AB650(a, b);
    if (o) {
        fn_801E18E4(o, 3);
        o = 0;
    }
    fn_802AB564(a, b, o);
}
