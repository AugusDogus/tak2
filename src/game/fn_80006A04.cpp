extern "C" {
extern int lbl_80390900[42];
char* fn_801D5FBC(void*, void*, int);
char* fn_8023B9F8(void*, int);
int fn_802AD408(void*);
void fn_802AB564(void*, void*, int);
}
// Script: result = no skeleton node of actor arg0 is active.
extern "C" void fn_80006A04(void* a, void* b) {
    int none = 1;
    char* actor = fn_801D5FBC(a, b, 0);
    for (int i = 0; i < 42; i++) {
        if (fn_802AD408(fn_8023B9F8(actor, lbl_80390900[i])) == 1) {
            none = 0;
            break;
        }
    }
    fn_802AB564(a, b, none);
}
