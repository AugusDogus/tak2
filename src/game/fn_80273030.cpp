#include "port/types.h"
struct Group { GP(Group) next; S32 id; U16 key, flags; char entries[0xc]; };
struct GList { GP(Group) head; GP(Group) tail; S32 count; };
extern "C" {
extern GList lbl_803D6D68;               // groups
extern char lbl_803D6D5C[];              // group pool
extern char lbl_803831C4[];
Group* fn_801BBBB8(char*);               // pool alloc
void fn_80272D20(void);                  // out of memory
void SList__PushFront(GList*, Group*);        // append
void fn_801BBAB8(char*, int);            // list ctor
void fn_80273894(Group*, char*);
}
// Group with id (created with key when missing), 0 when out of memory.
extern "C" Group* Database__GetOrCreateType(int id, unsigned short key)
{
    Group* g;
    for (g = lbl_803D6D68.head; g; g = g->next)
        if (g->id == id) break;
    if (!g) {
        g = fn_801BBBB8(lbl_803D6D5C);
        if (!g) {
            fn_80272D20();
            return 0;
        }
        SList__PushFront(&lbl_803D6D68, g);
        g->id = id;
        g->key = key;
        g->flags = 0;
        fn_801BBAB8(g->entries, 0);
        fn_80273894(g, lbl_803831C4);
    }
    return g;
}
