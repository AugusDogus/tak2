#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void File__Flush(char*);
int MemFree(void*);                 // free
int FileHandle__Close(void*, int);            // close file
}
// Stream close: flush, free the write buffer, close the file, free owned data.
extern "C" int File__Release(char* s)
{
    File__Flush(s);
    if (F(void*, s, 0x18)) {
        MemFree(F(void*, s, 0x18));
        F(void*, s, 0x18) = 0;
    }
    if (F(void*, s, 0x14)) {
        FileHandle__Close(F(void*, s, 0x14), 0);
        F(void*, s, 0x14) = 0;
    }
    F(int, s, 0x10) = 0;
    F(int, s, 0xc) = 0;
    if (F(int, s, 4) && F(void*, s, 0)) MemFree(F(void*, s, 0));
    F(void*, s, 0) = 0;
}
