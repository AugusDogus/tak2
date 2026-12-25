#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int FileHandle__Write(void*, void*, int, int);   // write
// Stream flush: write the buffered bytes.
extern "C" void File__Flush(char* s)
{
    if (F(void*, s, 0x18)) {
        if (F(int, s, 0x1c)) FileHandle__Write(F(void*, s, 0x14), F(void*, s, 0x18), F(int, s, 0x1c), 0);
        F(int, s, 0x1c) = 0;
    }
}
