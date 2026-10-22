extern "C" {
char* fn_80273724(int, const char*);     // find
int fn_80190E70(const char*);            // strlen
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_80190DEC(char*, const char*);    // strcpy
int fn_80272F38(void*, int, char*, int, int, int, int);   // add entry
}
// Add a copy of name under key unless it is already there.
extern "C" int fn_80273690(void* o, int key, const char* name)
{
    if (fn_80273724(key, name)) return 1;
    char* copy = fn_801BA0CC(fn_80190E70(name) + 1, 8);
    fn_80190DEC(copy, name);
    return fn_80272F38(o, key, copy, 0xfffd, 1, 0, fn_80190E70(name) + 1);
}
