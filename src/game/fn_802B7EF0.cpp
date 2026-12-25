extern "C" {
extern char lbl_803DAF34[];              // texture set list
void SList__Remove(char*, void*);          // remove
void SList__PushFront(char*, void*);          // append
}
// Move texture set s to the end of the list (most recently used).
extern "C" void fn_802B7EF0(void* s)
{
    SList__Remove(lbl_803DAF34, s);
    SList__PushFront(lbl_803DAF34, s);
}
