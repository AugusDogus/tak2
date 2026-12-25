extern "C" {
char* Database__FindRecordByPath(int, const char*);     // find
int strlen(const char*);            // strlen
char* MemAlloc(int, int);             // aligned heap allocation
int strcpy(char*, const char*);    // strcpy
int Database__RegisterRecord(void*, int, char*, int, int, int, int);   // add entry
}
// Add a copy of name under key unless it is already there.
extern "C" int Database__RegisterRecordByPath(void* o, int key, const char* name)
{
    if (Database__FindRecordByPath(key, name)) return 1;
    char* copy = MemAlloc(strlen(name) + 1, 8);
    strcpy(copy, name);
    return Database__RegisterRecord(o, key, copy, 0xfffd, 1, 0, strlen(name) + 1);
}
