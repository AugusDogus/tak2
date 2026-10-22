extern "C" {
extern int lbl_80390900[42];
char* fn_801D5FBC(void*, void*, int);
char* fn_8023B9F8(void*, int);
void fn_802AD37C(void*, int);
}
// Script: deactivate every skeleton node of actor arg0.
extern "C" void fn_80006A88(void* a, void* b) {
    char* actor = fn_801D5FBC(a, b, 0);
    for (int i = 0; i < 42; i++) fn_802AD37C(fn_8023B9F8(actor, lbl_80390900[i]), 0);
}
