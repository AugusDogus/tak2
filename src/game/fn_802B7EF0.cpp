extern "C" {
extern char lbl_803DAF34[];              // texture set list
void fn_801BBB44(char*, void*);          // remove
void fn_801BBC00(char*, void*);          // append
}
// Move texture set s to the end of the list (most recently used).
extern "C" void fn_802B7EF0(void* s)
{
    fn_801BBB44(lbl_803DAF34, s);
    fn_801BBC00(lbl_803DAF34, s);
}
