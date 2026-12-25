extern "C" {
extern int lbl_80390900[42];
char* ts_PopActor(void*, void*, int);
char* fn_8023B9F8(void*, int);
int Bone__IsRenderable(void*);
void ts_PushInt(void*, void*, int);
}
// Script: result = no skeleton node of actor arg0 is active.
extern "C" void Planetarium__TowerIsAllGunkClear(void* a, void* b) {
    int none = 1;
    char* actor = ts_PopActor(a, b, 0);
    for (int i = 0; i < 42; i++) {
        if (Bone__IsRenderable(fn_8023B9F8(actor, lbl_80390900[i])) == 1) {
            none = 0;
            break;
        }
    }
    ts_PushInt(a, b, none);
}
