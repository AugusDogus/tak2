extern "C" {
extern int lbl_80390900[42];
char* ts_PopActor(void*, void*, int);
char* fn_8023B9F8(void*, int);
void Bone__SetHidden(void*, int);
}
// Script: deactivate every skeleton node of actor arg0.
extern "C" void Planetarium__TowerHideAllGunk(void* a, void* b) {
    char* actor = ts_PopActor(a, b, 0);
    for (int i = 0; i < 42; i++) Bone__SetHidden(fn_8023B9F8(actor, lbl_80390900[i]), 0);
}
