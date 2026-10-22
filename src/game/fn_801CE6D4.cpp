#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801CED04(void* rd, int);
int fn_801CEDE4(void* rd, char* buf, int n);
void fn_801CED5C(void* rd);
int fn_801CEBB8(void* o, char* line, S32* key, S32* val);
}
// Listener: link at +4, vptr at +8 (slot 2 = Parse(line, section)).
struct Lst {
    char pad[4]; GP(Lst) next;
    VS2(a) virtual int Parse(char* line, int section);
};
// Settings object: reader at +8, vptr at +0x10 (slots 2, 3 convert key / value, slot 4 combines them into a section index).
struct Cfg {
    S32 first; GP(Lst) lst; S32 rd; S32 pad;
    VS2(a) virtual int Key(int k);
    virtual int Val(int v);
    virtual int Make(int a, int b);
};
// Read the settings file line by line: "key=value" lines select a section, other lines are offered to the listeners of the current section. Returns 0 when the file cannot be opened.
extern "C" int fn_801CE6D4(Cfg* o, int pa4)
{
    char buf[0x100];
    int key;
    int val;
    void* rd = &o->rd;
    fn_801CED04(rd, pa4);
    bool ok = o->rd != 0;
    if (!ok) return 0;
    int cur = -1;
    void* rd2 = rd;
    while (fn_801CEDE4(rd2, buf, 0x100) > 0) {
        if (fn_801CEBB8(o, buf, &key, &val)) {
            cur = o->Make(o->Key(key), o->Val(val));
        } else if (cur >= 0) {
            for (Lst* n = o->lst; n; n = n->next)
                if (n->Parse(buf, cur)) break;
        }
    }
    fn_801CED5C(rd2);
    return 1;
}
