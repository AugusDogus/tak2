#include "port/types.h"
struct Entry { GP(Entry) next; GP(char) name; U16 kind, flags; char text[0x20]; S32 id; S32 size; };
struct Mgr {
    char pad[0x3c];
    GP(Entry) ecur;
    U16 kind;
    GP(char) text;
    S32 id;
    GP(U16) outKind;
    GP(GP(char)) outText;
    GP(S32) outSize;
    GP(S32) outId;
};
extern "C" {
extern Mgr lbl_803D6D58;
int fn_802737C0(const char*, const char*);   // compare names, 0 when equal
}
// First entry from e passing the filter (kind 0xfffe = any, text, id); fills the out fields, returns its name.
extern "C" char* fn_80273484(Entry* e)
{
    Mgr* m = &lbl_803D6D58;
    int found = 0;
    m->ecur = e;
    if (!e) return 0;
    do {
        unsigned short ek = 0xfffe;
        unsigned short k = lbl_803D6D58.kind;
        if (k != 0xfffe) ek = lbl_803D6D58.ecur->kind;
        char* t = 0;
        if (lbl_803D6D58.text) t = lbl_803D6D58.ecur->text;
        int id = 0;
        if (lbl_803D6D58.id) id = lbl_803D6D58.ecur->id;
        if (ek == k && id == lbl_803D6D58.id) {
            if (!t) {
                if (!lbl_803D6D58.text) found = 1;
            } else if (lbl_803D6D58.text) {
                found = fn_802737C0(t, lbl_803D6D58.text) == 0;
            }
        }
        if (found) break;
    } while ((lbl_803D6D58.ecur = lbl_803D6D58.ecur->next) != 0);
    Mgr* g = &lbl_803D6D58;
    if (!g->ecur) return 0;
    if (g->outKind) *g->outKind = g->ecur->kind;
    if (g->outText) *g->outText = g->ecur->text;
    if (g->outSize) *g->outSize = g->ecur->size;
    if (g->outId) *g->outId = g->ecur->id;
    Entry* r = g->ecur;
    char* n = r->name;
    g->ecur = r->next;
    return n;
}
