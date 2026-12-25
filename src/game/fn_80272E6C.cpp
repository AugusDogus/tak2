#include "port/types.h"
struct Entry { GP(Entry) next; GP(char) name; U16 kind, flags; };
struct Group { GP(Group) next; S32 id; U16 key, flags; GP(Entry) entries; };
extern "C" {
extern GP(Group) lbl_803D6D68[];            // group list head
extern char lbl_80383198[];
extern char gScriptSystem[];              // id counter
void fn_80273894(Group*, char*);
void fn_80273898(Entry*, Group*, char*);
void fn_802A52E4(char*);
}
// Mark every group (4) and entry (2) and notify, then reset the id counter.
extern "C" void Database__FinalizeRegistration(void)
{
    for (Group* g = lbl_803D6D68[0]; g; g = g->next) {
        g->flags |= 4;
        fn_80273894(g, lbl_80383198);
        for (Entry* e = g->entries; e; e = e->next) {
            e->flags |= 2;
            fn_80273898(e, g, lbl_80383198);
        }
    }
    fn_802A52E4(gScriptSystem);
}
