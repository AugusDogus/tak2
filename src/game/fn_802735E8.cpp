#include "port/types.h"
struct Entry;
struct Group { GP(Group) next; S32 id; U16 key, flags; GP(Entry) entries; };
struct GList { GP(Group) head; GP(Group) tail; S32 count; };
struct Mgr {
    char pad[0x40];
    U16 kind;
    GP(char) text;
    S32 id;
    GP(U16) outKind;
    GP(GP(char)) outText;
    GP(S32) outSize;
    GP(S32) outId;
};
extern "C" {
extern GList lbl_803D6D68;
extern Mgr lbl_803D6D58;
char* fn_80273484(Entry*);
}
// Start a filtered entry search in group gid; 0 when the group is missing or nothing passes.
extern "C" char* Database__FindObjectByType(int gid, unsigned short kind, char* text, int id, U16* outKind,
                             GP(char)* outText, S32* outSize, S32* outId)
{
    Group* g;
    for (g = lbl_803D6D68.head; g; g = g->next)
        if (gid == g->id) break;
    if (!g) return 0;
    Mgr* m = &lbl_803D6D58;
    m->kind = kind;
    m->text = text;
    m->id = id;
    m->outKind = outKind;
    m->outText = outText;
    m->outSize = outSize;
    m->outId = outId;
    return fn_80273484(g->entries);
}
