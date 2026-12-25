#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520010=0 PPC_RET=fn_80190C20=0,fn_801CDEFC=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520010=1,0x92520014=1,0x92520018=2,0x9252001c=1 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520010=2,0x92520014=3 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520010=2,0x92520014=1 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520010=3,0x92520014=3 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520010=3,0x92520014=1 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=4,0x92520014=1,0x92520018=2,0x9252001c=1,0x92500000=0x92510000,0x92500004=1,0x92510000=0x92520000,0x92520024=0 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92510000,0x92500004=2,0x92510000=0x92520000,0x92510004=0x92530000 PPC_RET=fn_80190C20=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
extern "C" {
extern S32 lbl_80405F88;
int fn_801CDEFC(S32*, int, int);
int fn_80190C20(const char*, const char*);   // strcmp
}
struct NameList {
    GP(GP(const char)) data;
    S32 count;
    GP(const char)& operator[](int i) { return data[i]; }
};
struct SoundGroup {
    char name[0x10];
    S32 mode;          // +0x10: 0 random, 1 shuffled step, 2 sequence (hold last), 3 cycle
    S32 cur;           // +0x14
    S32 start;         // +0x18
    S32 step;          // +0x1c
    NameList names;    // +0x20
};
struct GroupList {
    GP(GP(SoundGroup)) data;
    S32 count;
    GP(SoundGroup)& operator[](int i) { return data[i]; }
};
extern "C" void fn_80033A40(SoundGroup*, int);

// Pick the next variant of the named sound group (0 if there is no such group).
extern "C" const char* fn_8003389C(GroupList* l, const char* name) {
    for (int i = 0; i < l->count; i++) {
        if (fn_80190C20((*l)[i]->name, name) == 0) {
            SoundGroup* g = (*l)[i];
            int n = g->names.count;
            if (n <= 0) return 0;
            int idx;
            switch (g->mode) {
            case 0:
                idx = fn_801CDEFC(&lbl_80405F88, 0, n - 1);
                break;
            case 1:
                g->cur = (g->cur + g->step) % n;
                idx = g->cur;
                if (idx == g->start) fn_80033A40(g, 0);
                break;
            case 2:
                idx = g->cur;
                g->cur = idx + 1;
                if (idx + 1 >= n) g->cur = n - 1;
                break;
            case 3:
                idx = g->cur;
                g->cur = (idx + 1) % n;
                break;
            }
            return g->names[idx];
        }
    }
    return 0;
}
