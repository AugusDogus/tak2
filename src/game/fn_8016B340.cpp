#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036ABF8[];              // vtable of the component
extern char lbl_8036AD38[], lbl_8036AD20[];     // vtables of its state objects (first one, the other four)
extern char lbl_8036AD08[];              // vtable of its animation-event handlers
extern Pmf lbl_80365704, lbl_8036570C, lbl_80365714, lbl_8036571C, lbl_80365724;   // state update methods
extern Pmf lbl_8036573C, lbl_8036575C, lbl_80365778, lbl_8036579C;                 // event handler methods
extern char lbl_8036572C[], lbl_80365744[], lbl_80365764[], lbl_80365780[], lbl_803657A4[];   // event names
void fn_80182C20();
void fn_8011501C(char*, void*, const char*, char*, int);    // register a named callback on the player
void fn_80115048(void*, void*, const char*, int);           // register a named member handler on the player
void fn_80119EA8(char*);
void fn_80177B08(char*, char*);
void fn_802D6D08(void*);                 // text widget constructor
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
static inline void Handler0(char* s, int off)
{
    F(GP(char), s, off) = lbl_8036AD08;
    F(S32, s, off + 4) = 0;
    F(S32, s, off + 8) = 0;
    F(S32, s, off + 0xc) = 0;
}
static inline void Bind(char* s, int off, const Pmf* m, const char* name)
{
    char* owner = F(GP(char), s, 0);
    F(GP(char), s, off + 4) = s;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    fn_80115048(owner, s + off, name, 0);
}
// Constructor of a float-board ride component (s) of the player `owner`: five state objects (s+0xf0..s+0x130, each a
// vptr, the component and a member-function pointer), four animation-event handlers (s+0x144..s+0x174), four text
// widgets, the sub-object at s+0xa5c; then one plain callback and the four handlers are registered on the player.
extern "C" char* fn_8016B340(char* s, char* owner, U32 arg)
{
    F(GP(char), s, 0) = owner;
    F(GP(char), s, 4) = lbl_8036ABF8;
    fn_80119EA8(s + 8);
    State(s, 0xf0, lbl_8036AD38, &lbl_80365704);
    State(s, 0x100, lbl_8036AD20, &lbl_8036570C);
    State(s, 0x110, lbl_8036AD20, &lbl_80365714);
    State(s, 0x120, lbl_8036AD20, &lbl_8036571C);
    State(s, 0x130, lbl_8036AD20, &lbl_80365724);
    F(U32, s, 0x140) = arg;
    Handler0(s, 0x144);
    Handler0(s, 0x154);
    Handler0(s, 0x164);
    Handler0(s, 0x174);
    fn_802D6D08(s + 0x184);
    fn_802D6D08(s + 0x370);
    fn_802D6D08(s + 0x55c);
    fn_802D6D08(s + 0x748);
    fn_80177B08(s + 0xa5c, s);
    F(S32, s, 0x96c) = 0;
    F(S32, s, 0xcfc) = 0;
    F(S32, s, 0xd00) = 0;
    F(S32, s, 0x978) = 0;
    F(S32, s, 0x97c) = 0;
    F(S32, s, 0x984) = 0;
    F(S32, s, 0x980) = 0;
    F(S32, s, 0x988) = 0;
    F(S32, s, 0x98c) = 0;
    F(S32, s, 0x990) = 0;
    F(S32, s, 0x994) = 0;
    F(S32, s, 0x940) = 1;
    fn_8011501C(F(GP(char), s, 0), (void*)fn_80182C20, lbl_8036572C, s, 0);
    Bind(s, 0x144, &lbl_8036573C, lbl_80365744);
    Bind(s, 0x154, &lbl_8036575C, lbl_80365764);
    Bind(s, 0x164, &lbl_80365778, lbl_80365780);
    Bind(s, 0x174, &lbl_8036579C, lbl_803657A4);
    return s;
}
